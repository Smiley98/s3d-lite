-- Export Compile Commands module for clangd support
require "ecc/ecc"

WORKSPACE_NAME = 's3d-lite'
RL_VER = "6.2"
RL_DIR = "external/raylib-" .. RL_VER

newoption
{
    trigger = "graphics",
    value = "OPENGL_VERSION",
    description = "version of OpenGL to build raylib against",
    allowed = {
        { "opengl43", "OpenGL 4.3"},
        { "software", "OpenGL 1.1 Software Render"}
    },
    default = "opengl43"
}

newoption
{
    trigger = "backend",
    value = "BACKEND_TYPE",
    description = "Backend Platform to use",
    allowed = {
        { "glfw", "GLFW"},
        { "rgfw", "RGFW"},
        { "win32", "WIN32"},
    },
    default = "glfw"
}

newaction {
    trigger = "clean",
    description = "Remove generated project files",
    execute = function()
        os.rmdir("../bin")
        os.rmdir("../obj")
        os.rmdir("../.vs")
        os.remove("../*.sln")
        os.remove("../*.vcxproj")
        os.remove("../*.vcxproj.user")
        os.remove("../*.vcxproj.filters")
    end
}

function is_folder_empty(path)
    local files = os.matchfiles(path .. "/*")
    local dirs = os.matchdirs(path .. "/*")
    return #files == 0 and #dirs == 0
end

function download_progress(total, current)
    local ratio = current / total;
    ratio = math.min(math.max(ratio, 0), 1);
    local percent = math.floor(ratio * 100);
    print("Download progress (" .. percent .. "%/100%)")
end

function download_helper(library_name, library_version, github_user)
    local lib_folder_name = library_name .. "-" .. library_version
    local lib_file_name = library_name .. "-" .. library_version .. ".zip"

    local has_raylib = os.isdir(lib_folder_name) and os.isfile(lib_file_name)
    if has_raylib then
        print(library_name .. "-" .. library_version .. " already exists, skipping download")
        return
    end

    print(library_name .. "-" .. library_version .. " not found, downloading from github")
            
    local url = "https://github.com/" .. github_user .. "/" .. library_name .. "/archive/refs/tags/" .. library_version .. ".zip"
    local http_options = {
        progress = download_progress,
        headers = { "From: Premake", "Referer: Premake" }
    }

    local result_str, response_code = http.download(url, lib_file_name, http_options)
    if result_str == "OK" then
        print("Successfully downloaded " .. library_name)
        zip.extract(lib_file_name, os.getcwd())
        os.remove(lib_file_name)
    else
        print("Failed to download" .. library_name .. " from " .. url)
    end
end

function download_raygui()

end

function build_externals()
    if (os.isdir('build_files') == false) then
        os.mkdir('build_files')
    end

    if (os.isdir('external') == false) then
        os.mkdir('external')
    end

    os.chdir("./external")
    download_helper("raylib", "6.2", "raysan5")
    os.chdir("../")
end

function platform_defines()
     filter {"options:backend=glfw"}
        defines{"PLATFORM_DESKTOP"}

    filter {"options:backend=rgfw"}
        defines{"PLATFORM_DESKTOP_RGFW"}

    filter {"options:backend=win32"}
        defines{"PLATFORM_DESKTOP_WIN32"}

    filter {"options:graphics=opengl43"}
        defines{"GRAPHICS_API_OPENGL_43"}

    filter {"options:graphics=software"}
        defines{"GRAPHICS_API_OPENGL_SOFTWARE"}

    filter {}
end

build_externals()

workspace (WORKSPACE_NAME)
    location "../"
    configurations { "Debug", "Release"}
    platforms { "x64"}

    defaultplatform ("x64")

    filter "configurations:Debug"
        defines { "DEBUG" }
        symbols "On"

    filter "configurations:Release"
        defines { "NDEBUG" }
        optimize "On"

    filter {"configurations:Release", "action:vs*"}
       linktimeoptimization "On"

    filter { "platforms:x64" }
        architecture "x86_64"

    filter {}

    targetdir "bin/%{cfg.buildcfg}/"


    startproject(WORKSPACE_NAME)

    project (WORKSPACE_NAME)
        kind "ConsoleApp"
        location "../"
        targetdir "../bin/%{cfg.buildcfg}"

        print(path.getabsolute("../src/main.cpp"))

        filter {"system:windows", "configurations:Release", "action:gmake*"}
            kind "WindowedApp"
            buildoptions { "-Wl,--subsystem,windows" }

        filter {"system:windows", "configurations:Release", "action:vs*"}
            kind "WindowedApp"
            entrypoint "mainCRTStartup"

        filter "action:vs*"
            debugdir "$(SolutionDir)"

        filter {"action:gmake*"} -- Uncoment if you need to force StaticLib
--          buildoptions { "-static" }
        filter{}

        --["Header Files/*"] --> Physical folders are part of IDE filter ie Header Files/Math/Vector/vector3.h
        --["Header Files"]   --> Physical folders are NOT part of IDE filter ie Header Files/vector3.h
        vpaths 
        {
            --["Header Files/*"] = { "../src/**.h",  "../src/**.hpp"},
            --["Source Files/*"] = {"../src/**.c", "../src/**.cpp"},
            --["Windows Resource Files/*"] = {"../src/**.rc", "../src/**.ico"},
            --["Game Resource Files/*"] = {"../resources/**"},
            --["S3D"] = { "../src/main.cpp",  "../src/S3D.cpp"} -- This works if I to organize files manually
            ["S3D"] = { "../src/**.h", "../src/**.cpp" }        -- Easiest for now
        }
        
        files {"../src/**.c", "../src/**.cpp", "../src/**.h", "../src/**.hpp"}

        filter { "files:../src/**.cpp or ../src/**.c", "files:not ../src/main.cpp" }
            buildaction "None"
        filter {}
        
        --filter {"system:windows", "action:vs*"}
            --files {"../src/*.rc", "../src/*.ico"}
            --files {"../resources/**"}
        --filter{}
        
        includedirs { "../src" --[[os.matchdirs("../src/**") ]]}
        includedirs { "../include" }

        links {"raylib"}

        cdialect "C17"
        cppdialect "C++20"

        includedirs {RL_DIR .. "/src" }

        flags { "ShadowedVariables"}
        platform_defines()

        filter "action:vs*"
            defines{"_WINSOCK_DEPRECATED_NO_WARNINGS", "_CRT_SECURE_NO_WARNINGS"}
            dependson {"raylib"}
            links {"raylib.lib"}
            characterset ("Unicode")
            buildoptions { "/Zc:__cplusplus" }

        filter "system:windows"
            defines{"_WIN32"}
            links {"winmm", "gdi32", "opengl32"}
            libdirs {"../bin/%{cfg.buildcfg}"}

        filter "system:linux"
            links {"pthread", "m", "dl", "rt"}

        filter {"system:linux", "options:wayland=off"}
            links {"X11"}

        filter "system:macosx"
            links {"OpenGL.framework", "Cocoa.framework", "IOKit.framework", "CoreFoundation.framework", "CoreAudio.framework", "CoreVideo.framework", "AudioToolbox.framework"}

        filter{}
        

    project "raylib"
        kind "StaticLib"
    
        platform_defines()

        location "../"

        language "C"
        targetdir "../bin/%{cfg.buildcfg}"
        
        cdialect "C17"
        cppdialect "C++20"
        
        filter {}

        filter "action:vs*"
            defines{"_WINSOCK_DEPRECATED_NO_WARNINGS", "_CRT_SECURE_NO_WARNINGS"}
            characterset ("Unicode")
            buildoptions { "/Zc:__cplusplus" }
        filter{}

        includedirs {RL_DIR .. "/src", RL_DIR .. "/src/external/glfw/include" }
        vpaths
        {
            ["Header Files"] = { RL_DIR .. "/src/**.h"},
            ["Source Files/*"] = { RL_DIR .. "/src/**.c"},
        }
        files {RL_DIR .. "/src/*.h", RL_DIR .. "/src/*.c"}

        removefiles {RL_DIR .. "/src/rcore_*.c"}

        filter { "system:macosx", "files:" .. RL_DIR .. "/src/rglfw.c" }
            compileas "Objective-C"

        filter{}
