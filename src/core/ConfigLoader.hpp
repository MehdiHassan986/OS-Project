#pragma once

#include "core/PCB.hpp"

#include <cstdint>
#include <fstream>
#include <memory>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace ossim {

struct ScenarioConfig {
    std::string name;
    std::uint64_t maxTicks{100};
    std::vector<std::shared_ptr<PCB>> processes;
};

class ConfigLoader {
public:
    static ScenarioConfig load(const std::string& path) {
        std::ifstream file(path);
        if (!file) throw std::runtime_error("cannot open configuration: " + path);

        std::ostringstream buffer;
        buffer << file.rdbuf();
        const std::string text = buffer.str();

        ScenarioConfig config;
        config.name = extractString(text, "scenario");
        config.maxTicks = extractUnsigned(text, "maxTicks");

        std::regex processObject("\\{\\s*\\\"pid\\\"\\s*:\\s*(\\d+)\\s*,\\s*\\\"(?:arrival|arrivalTime)\\\"\\s*:\\s*(\\d+)\\s*,\\s*\\\"(?:burst|burstTime)\\\"\\s*:\\s*(\\d+)(?:\\s*,\\s*\\\"priority\\\"\\s*:\\s*(-?\\d+))?\\s*\\}");

        for (std::sregex_iterator it(text.begin(), text.end(), processObject), end; it != end; ++it) {
            const std::smatch& match = *it;
            auto pcb = std::make_shared<PCB>();
            pcb->pid = std::stoll(match[1].str());
            pcb->arrivalTime = std::stoull(match[2].str());
            pcb->burstTime = std::stoull(match[3].str());
            pcb->remainingTime = pcb->burstTime;
            pcb->priority = match[4].matched ? std::stoi(match[4].str()) : 0;
            pcb->name = "P" + std::to_string(pcb->pid);
            config.processes.push_back(pcb);
        }

        if (config.name.empty()) config.name = "unnamed-scenario";
        return config;
    }

private:
    static std::string extractString(const std::string& text, const std::string& key) {
        const std::regex pattern("\\\"" + key + "\\\"\\s*:\\s*\\\"([^\\\"]+)\\\"");
        std::smatch match;
        return std::regex_search(text, match, pattern) ? match[1].str() : "";
    }

    static std::uint64_t extractUnsigned(const std::string& text, const std::string& key) {
        const std::regex pattern("\\\"" + key + "\\\"\\s*:\\s*(\\d+)");
        std::smatch match;
        if (!std::regex_search(text, match, pattern)) return 100;
        return std::stoull(match[1].str());
    }
};

} // namespace ossim
