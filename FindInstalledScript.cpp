
#include <filesystem>
#include <optional>
#include <string>
#include <limits.h>
#include <unistd.h>
#include "Launcher.hpp"

#ifdef  __linux__


std::optional<std::filesystem::path> executalbe_path()
{
    char buf[PATH_MAX];
    ssize_t length = ::readlink("/proc/self/exe", buf, sizeof(buf)-1);
    if (length == -1)
    {
        return std::nullopt;
    }
    buf[length] = '\0';
    return std::filesystem::path(buf);
}
#endif //  __linux__




std::optional<std::filesystem::path> search_launch_script(std::filesystem::path &base_path)
{

    if(IsValidLuaFile(base_path / "Launch.lua").has_value())
        return base_path / "Launch.lua";

    if(IsValidLuaFile(base_path / "src/Launch.lua").has_value())
        return base_path / "src/Launch.lua";


    if(base_path.string().ends_with("runtime"))
        if(IsValidLuaFile(base_path.parent_path() / "src/Launch.lua").has_value())
            return base_path.parent_path() / "src/Launch.lua";

    return std::nullopt;
}




std::optional<std::filesystem::path> FindInstalledScript()
{
    // Search in up to 4 locations:
    // 1. relative to the launcher binary
    // 2. search Windows registry
    // 3. search %AppData%
    // 4. search %Programfiles%
    
    // Search locally relative to the launcher binary

#ifdef  __linux__
    auto base_path = executalbe_path();
    if (!base_path.has_value())
        return std::nullopt;

    return search_launch_script(base_path.value());


#elif _WIN32
    // TODO implement Windows API
#endif 

}
