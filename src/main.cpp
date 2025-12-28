#include <iostream>
#include <cstdlib>
#include <thread>
#include <atomic>
#include <csignal>

#include <mosquitto.h>

#include "mqtt_client.h"
#include "mqtt_topics.h"
#include "telemetry_payload.h"
#include "app_config.h"
#include "logger.h"

static std::atomic<bool> g_running {true};

static void handle_signal(int) {
    g_running.store(false, std::memory_order_relaxed);
}

int main() {
    // Signals
    std::signal(SIGINT, handle_signal); // crtl+c
    std::signal(SIGTERM, handle_signal); // kill, docker stop, systemd stop, etc.

    logger::set_level(logger::Level::Info);
    LOG_INFO("Starting temperature sensor publisher");
    // if project was larger, move to init function call
    mosquitto_lib_init();

    // read config
    App_config cfg;
    try {
        LOG_INFO("Reading config file (log level will be applied after load)");
        cfg = load_config_or_throw("config/config.json");
    } catch (const std::exception& e) {
        LOG_ERROR(std::string("Config error: ") + e.what());
        mosquitto_lib_cleanup();
        return EXIT_FAILURE;
    }

    logger::set_level(logger::parse_level(cfg.log_level));
    LOG_INFO("Config loaded successfully");
    LOG_INFO("Client ID " + cfg.client_id);
    LOG_INFO("Broker: " + cfg.host + ":" + std::to_string(cfg.port));
    LOG_INFO("Interval ms: " + std::to_string(cfg.interval_ms));
    LOG_INFO("Metrics: " + std::to_string(cfg.metrics.size()) + " metrics");

    MqttClient mqtt(cfg.host, cfg.port, cfg.client_id);
    LOG_INFO("Connecting to broker");
    if (!mqtt.connect(cfg.keepalive_s)) {
        mosquitto_lib_cleanup();
        return EXIT_FAILURE;
    }

    std::uint64_t seq = 0;
    while (g_running.load(std::memory_order_relaxed) && seq < 10) {
        mqtt.tick();

        for (const auto& metric : cfg.metrics) {
            double value = metric.start + (metric.step * static_cast<double>(seq));

            auto payload = make_payload_v1(cfg.client_id, metric.name, metric.unit, value, seq);
            const std::string topic = mqtt_topics::make_topic(cfg.client_id, metric.topic_suffix);

            mqtt.publish(topic, payload.dump(), cfg.qos, cfg.retain);
            LOG_DEBUG("Payload: " + payload.dump(2));
        }

        ++seq;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // if project was larger, move to close function call
    LOG_INFO("Shutting down...");
    mqtt.stop();
    mosquitto_lib_cleanup();

    return EXIT_SUCCESS;
}