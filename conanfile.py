from conan import ConanFile
from conan.tools.cmake import CMakeDeps, CMakeToolchain


class ZumbikeaConan(ConanFile):
    name = "zumbikea"
    version = "0.1.0"

    settings = "os", "arch", "compiler", "build_type"

    requires = (
        "gtest/1.18.0",
        "sfml/3.1.0",
    )

    def layout(self):
        self.folders.build = "."
        self.folders.generators = "generators"

    def generate(self):
        CMakeDeps(self).generate()

        toolchain = CMakeToolchain(self)
        toolchain.generator = "Ninja"
        toolchain.user_presets_path = False
        toolchain.generate()
