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