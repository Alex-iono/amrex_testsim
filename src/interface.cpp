#include <filesystem>
#include <string>
#include <stdexcept>
#include <toml++/toml.hpp>
#include <iostream>

#include "interface.hpp"

IOInterface::IOInterface(int argc, char* argv[])
{
    std::cout << " -> Initializing Interface ..." << std::endl;
    std::filesystem::path m_output_dir = std::filesystem::current_path();

    if (argc != 1){
        try
        {
            if (!std::filesystem::exists(argv[1]))
            {
                std::cerr << "[Interface] Config file not found: " << argv[1] << '\n';
            }
            m_input = toml::parse_file(argv[1]);

            if (auto output = m_input.get_as<std::string>("output")){
                m_output_dir /= static_cast<std::string>(*output);
                std::cout << " -> set output directory to: " << m_output_dir << std::endl;
            };
            
            std::cout << "###  Settings from TOML:  ###\n"
            << m_input << std::endl;
        }
        catch (const toml::parse_error& err)
        {
            std::cerr << "[Interface] Parse error: " << err.description()
                << "\n  at " << err.source().begin << '\n';
        }
    } else {
        throw std::runtime_error("Usage: <program> <config.toml>");
    }
};
