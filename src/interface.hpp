#include <toml++/toml.hpp>

/**
 * @brief Class for Input and Ouput handling
 * 
 */
class Interface{
private:
    std::filesystem::path output_dir;
public:
    toml::table input;

    /**
     * @brief Construct a new Settings object and load the TOML file.
     * @param path Path to the TOML configuration file.
     */
    explicit Interface(const std::filesystem::path& path);

    /**
     * @brief Checks if a key exists in the configuration.
     * @param key A dotted key path.
     * @return true if the key exists, false otherwise.
     */
    bool has(const std::string& key) const;

    /**
     * @brief Gets a value from the TOML configuration.
     * @tparam T The expected type (int, double, bool, std::string, etc.)
     * @param key A dotted key path (e.g., "database.port").
     * @return std::optional<T> containing the value if found and convertible.
     */
    template<typename T>
    std::optional<T> get(const std::string& key) const;

};