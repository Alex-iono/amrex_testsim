#pragma once

#include <filesystem>
#include <string>
#include <toml++/toml.hpp>

/**
 * @brief 
 * 
 * @param m_output_dir Output directory based on toml input
 */
class IOInterface{
private:
    std::filesystem::path m_output_dir;

public:
    toml::table m_input;

    /**
     * @brief Construct a new Interface and load the TOML configuration file.
     * 
     * Expects the first command-line argument (argv[1]) to be the path
     * to the TOML configuration file.
     * 
     * @param argc Number of command-line arguments.
     * @param argv Command-line argument array.
     */
    explicit IOInterface(int argc, char* argv[]);

    /**
     * @brief Checks if a key exists in the configuration.
     * @param key A dotted key path.
     * @return true if the key exists, false otherwise.
     */
    bool has(const std::string& key) const;

};