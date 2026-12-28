-- Export Compile Commands module for clangd support
require "ecc/ecc"

WORKSPACE_NAME = 's3d-lite'
RAYLIB_DIR = "external/raylib"
RAYGUI_DIR = "external/raygui"
FAST_OBJ_DIR = "external/fast_obj"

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

-- Downloads the src folder of a GitHub library, unless we already have it
function download_library(dir, tag, url)
    if os.isdir(dir) then return end

    print("Downloading " .. dir)
    os.execute("git -c advice.detachedHead=false clone --depth 1 --filter=blob:none --sparse --branch " .. tag .. " " .. url .. " " .. dir)
    os.execute("git -C " .. dir .. " sparse-checkout set src")

    -- Remove git's own data, so the library is just a plain folder in our project
    os.execute("{RMDIR} " .. dir .. "/.git")
end

function download_file(dir, name, url)
    if os.isfile(dir .. "/" .. name) then return end

    print("Downloading " .. name)
    os.mkdir(dir)
    http.download(url .. "/" .. name, dir .. "/" .. name)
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

download_library(RAYLIB_DIR, "6.2", "https://github.com/raysan5/raylib.git")
download_library(RAYGUI_DIR, "5.0", "https://github.com/raysan5/raygui.git")
download_file(FAST_OBJ_DIR, "fast_obj.h", "https://raw.githubusercontent.com/thisistherk/fast_obj/v1.3")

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

        filter { "files:../src/**.cpp or ../src/**.c", "files:not ../src/main.cpp", "files:not ../src/libraries.cpp" }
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

        includedirs {RAYLIB_DIR .. "/src", RAYGUI_DIR .. "/src", FAST_OBJ_DIR }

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

        filter {"system:linux", "options:backend=glfw"}
            links {"X11"}

        filter "system:macosx"
            links {"OpenGL.framework", "Cocoa.framework", "IOKit.framework", "CoreFoundation.framework", "CoreAudio.framework", "CoreVideo.framework", "AudioToolbox.framework"}

        filter{}
        

    project "raylib"
        kind "StaticLib"
    
        platform_defines()

        filter { "configurations:Debug", "options:graphics=opengl43" }
            defines { "RLGL_ENABLE_OPENGL_DEBUG_CONTEXT=1" }
        filter {}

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

        includedirs {RAYLIB_DIR .. "/src", RAYLIB_DIR .. "/src/external/glfw/include" }
        vpaths
        {
            ["Header Files"] = { RAYLIB_DIR .. "/src/**.h"},
            ["Source Files/*"] = { RAYLIB_DIR .. "/src/**.c"},
        }
        files {RAYLIB_DIR .. "/src/*.h", RAYLIB_DIR .. "/src/*.c"}

        filter {"system:linux", "options:backend=glfw"}
            defines{"_GLFW_X11"}
        filter{}

        removefiles {RAYLIB_DIR .. "/src/rcore_*.c"}

        filter { "system:macosx", "files:" .. RAYLIB_DIR .. "/src/rglfw.c" }
            compileas "Objective-C"

        filter{}
