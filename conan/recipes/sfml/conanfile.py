from conan import ConanFile
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain, cmake_layout
from conan.tools.files import get


class SfmlConan(ConanFile):
    name = "sfml"
    version = "3.1.0"
    package_type = "library"
    license = "Zlib"
    homepage = "https://www.sfml-dev.org"
    url = "https://github.com/SFML/SFML"
    description = "Simple and Fast Multimedia Library"

    settings = "os", "arch", "compiler", "build_type"

    options = {
        "shared": [True, False],
        "fPIC": [True, False],
    }
    default_options = {
        "shared": False,
        "fPIC": True,
    }

    def config_options(self):
        if self.settings.os == "Windows":
            del self.options.fPIC

    def configure(self):
        if self.options.shared:
            self.options.rm_safe("fPIC")

    def requirements(self):
        if self.settings.os in ["Macos", "Windows"]:
            self.requires("opengl/system")

        if self.settings.os == "Linux":
            self.requires("libudev/system")
            self.requires("opengl/system")
            self.requires("xorg/system")

    def layout(self):
        cmake_layout(self, src_folder="src")

    def source(self):
        get(
            self,
            url="https://github.com/SFML/SFML/archive/refs/tags/3.1.0.tar.gz",
            sha256="91209a112c2bd0bc6f4ce0d5f3e413cfb48b57c0de59f5507dc81f71b1ad7a5c",
            strip_root=True,
        )

    def generate(self):
        toolchain = CMakeToolchain(self)
        toolchain.variables["BUILD_SHARED_LIBS"] = self.options.shared
        toolchain.variables["SFML_BUILD_WINDOW"] = True
        toolchain.variables["SFML_BUILD_GRAPHICS"] = True
        toolchain.variables["SFML_BUILD_AUDIO"] = False
        toolchain.variables["SFML_BUILD_NETWORK"] = False
        toolchain.variables["SFML_USE_SYSTEM_DEPS"] = False
        toolchain.variables["SFML_GENERATE_PDB"] = False
        toolchain.variables["SFML_INSTALL_PKGCONFIG_FILES"] = False
        toolchain.variables["CMAKE_CXX_STANDARD"] = 17
        toolchain.generate()

        CMakeDeps(self).generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        CMake(self).install()

    def package_info(self):
        self.cpp_info.set_property("cmake_file_name", "SFML")

        suffix = "" if self.options.shared else "-s"
        if self.settings.build_type == "Debug":
            suffix += "-d"

        components = self.cpp_info.components
        components["system"].set_property("cmake_target_name", "SFML::System")
        components["system"].libs = [f"sfml-system{suffix}"]
        components["system"].defines = [] if self.options.shared else ["SFML_STATIC"]

        components["window"].set_property("cmake_target_name", "SFML::Window")
        components["window"].libs = [f"sfml-window{suffix}"]
        components["window"].requires = ["system"]

        if self.settings.os == "Linux":
            components["window"].requires.extend(
                ["libudev::libudev", "opengl::opengl", "xorg::xorg"]
            )
            components["window"].system_libs = ["dl", "pthread", "rt"]
        elif self.settings.os == "Windows":
            components["window"].requires.append("opengl::opengl")
            components["window"].system_libs = ["gdi32", "winmm"]
        elif self.settings.os == "Macos":
            components["window"].requires.append("opengl::opengl")
            components["window"].frameworks = [
                "OpenGL",
                "Foundation",
                "AppKit",
                "Carbon",
                "IOKit",
                "CoreServices",
            ]

        components["graphics"].set_property("cmake_target_name", "SFML::Graphics")
        components["graphics"].libs = [f"sfml-graphics{suffix}"]
        components["graphics"].requires = ["window"]
        components["graphics"].defines = [] if self.options.shared else ["SFML_STATIC"]
