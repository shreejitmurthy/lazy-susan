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
    files { "src/main.cc" }
    includedirs {
        "vendor",
        "vendor/fontstash/src",
        "vendor/glm"
    }
    buildoptions { "-Wall", "-Wextra", "-O2" }      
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
