set_xmakever("3.0.0")
includes("lib/commonlibob64")

set_project("RefProtected")
set_version("2.0.0")
set_license("GPL-3.0")
set_languages("c++23")
set_warnings("allextra")

add_rules("mode.debug", "mode.releasedbg")
set_defaultmode("releasedbg")

target("RefProtected", function()
    add_rules("commonlibob64.plugin", {
        name = "RefProtected",
        author = "MartinREVOL",
        description = "Protects individual actors that carry a marker item"
    })
    add_files("src/**.cpp")
    add_headerfiles("src/**.h")
    add_includedirs("src")
end)
