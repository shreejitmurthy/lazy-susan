---@diagnostic disable: undefined-global

workspace "LazySusan"
    configurations { "Release" }
    location "build"

project "lazysusan"
    kind "ConsoleApp"
    language "C++"
    toolset "clang"
    location "build"
    targetdir "build"
    objdir "build/obj"      
    files { 
        "src/main.cc", 
        
        "src/gfx/renderer.cc", 
        "src/gfx/text.cc", 
        "src/gfx/gui.cc",
        
        "src/app/input.cc", 
        "src/app/log.cc",
        
        "src/game/game.cc",

        "vendor/imgui/imgui.cpp",
        "vendor/imgui/imgui_draw.cpp",
        "vendor/imgui/imgui_tables.cpp",
        "vendor/imgui/imgui_widgets.cpp"
    }
    
    includedirs {
        "vendor",
        "vendor/fontstash/src",
        "vendor/glm",
        "include",
        "vendor/spdlog/include"
    }
    
    buildoptions { "-Wall", "-Wextra", "-O2", "-Wno-c99-designator", "-DLOG_USE_COLOR" }
    
    filter "files:**.cc"
        cppdialect "C++17"
            
    filter "system:macosx"
        files { "src/sokol.mm" }
        links {
            "Cocoa.framework",
            "QuartzCore.framework",
            "Metal.framework",
            "MetalKit.framework",
        }

    filter "system:not macosx"
        files { "src/sokol.cc" }
       
    filter "system:windows"
        links { "d3d11", "dxgi" }       
        filter {}
