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
    int m_argc;
    char** m_argv;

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
     * @brief Retrieves a configuration value associated with a given key and converts it to the specified type.
     *
     * This function looks up the provided key in the configuration table `m_input`. 
     * If the key exists, it returns the corresponding value cast to the requested type `T`. 
     * If the key is not found, it throws a `std::runtime_error`.
     *
     * @tparam T The expected type of the value to retrieve.
     * @param key The key identifying the configuration entry.
     * @return The value associated with the given key, converted to type `T`.
     *
     * @throws std::runtime_error If the key does not exist in the configuration.
     */
    template<typename  T>
    T safe_get(const std::string path) const{
        if (m_input.at_path(path).is<T>()) {
            return m_input.at_path(path).ref<T>();
        } else {
            throw std::runtime_error("Config: undefined key '" + path + "' or missmatching data type");
        }
    }; 

};