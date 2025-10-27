#include <filesystem>
#include <ostream>
#include <string>
#include <string_view>
#include <toml++/toml.hpp>
#include <iostream>

#include "interface.hpp"

Interface::Interface(const std::filesystem::path& path)
{
    std::cout << " -> Initializing Interface ..." << std::endl;
    
    toml::table input;
    std::filesystem::path output_dir = std::filesystem::current_path();

    try
    {
        if (!std::filesystem::exists(path))
        {
            std::cerr << "[Settings] Config file not found: " << path << '\n';
        }
        input = toml::parse_file(path.string());

        if (auto output = input.get_as<std::string>("output")){
            output_dir /= static_cast<std::string>(*output);
            std::cout << " -> set output directory to: " << output_dir << std::endl;
        };
        
        std::cout << "###  Settings from TOML:  ###\n"
        << input << std::endl;
    }
    catch (const toml::parse_error& err)
    {
        std::cerr << "[Settings] Parse error: " << err.description()
             << "\n  at " << err.source().begin << '\n';
    }
};
