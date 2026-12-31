from conan import ConanFile
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain, cmake_layout
from conan.errors import ConanInvalidConfiguration


class praxisRecipe(ConanFile):
    name = "praxis"
    package_type = "static-library"
    settings = "os", "compiler", "build_type", "arch"
    exports_sources = (
        "CMakeLists.txt",
        "cmake/**",
        "include/**",
        "src/**",
        "apps/**",
        "tests/**",
    )

    options = {
        "with_api": [True, False],
        "with_worker": [True, False],
        "with_tests": [True, False],
    }
    default_options = {
        "with_api": True,
        "with_worker": True,
        "with_tests": False,
    }

    def requirements(self):
        if self.requires is None:
            raise ConanInvalidConfiguration(
                "Requires is None, please check your configuration."
            )

        self.requires("agxx/0.2.1")
        # self.requires("libpqxx/...")

        # if self.options.with_api:
        #   self.requires("drogon/...")

        if getattr(self.options, "with_worker", False):
            self.requires(
                "aws-sdk-cpp/1.11.915",
                options={
                    "aws-sdk-cpp/*:sqs": True,
                    "aws-sdk-cpp/*:access-management": False,
                    "aws-sdk-cpp/*:cognito-identity": False,
                    "aws-sdk-cpp/*:iam": False,
                    "aws-sdk-cpp/*:identity-management": False,
                    "aws-sdk-cpp/*:kms": False,
                    "aws-sdk-cpp/*:monitoring": False,
                    "aws-sdk-cpp/*:polly": False,
                    "aws-sdk-cpp/*:s3": False,
                    "aws-sdk-cpp/*:s3-transfer": False,
                    "aws-sdk-cpp/*:s3-encryption": False,
                    "aws-sdk-cpp/*:sts": False,
                    "aws-sdk-cpp/*:text-to-speech": False,
                    "aws-sdk-cpp/*:transfer": False,
                    "aws-sdk-cpp/*:shared": False,
                },
            )

    def build_requirements(self):
        if self.test_requires is None:
            raise ConanInvalidConfiguration(
                "Test requires is None, please check your configuration."
            )

        if getattr(self.options, "with_tests", False):
            self.test_requires("gtest/1.18.0")

    def layout(self):
        cmake_layout(self)

    def generate(self):
        CMakeDeps(self).generate()
        CMakeToolchain(self).generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
