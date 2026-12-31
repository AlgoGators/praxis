FROM alpine:3.21 AS praxis-api

LABEL org.opencontainers.image.title="praxis-api"

CMD ["sh", "-c", "echo 'praxis-api is not implemented yet' >&2; exit 1"]

FROM gcc:14-bookworm AS build

WORKDIR /workspace

RUN apt-get update \
    && apt-get install --no-install-recommends -y \
        git \
        libcurl4-openssl-dev \
        libssl-dev \
        pkg-config \
        python3 \
        python3-pip \
        zlib1g-dev \
    && python3 -m pip install --break-system-packages --no-cache-dir \
        "cmake>=3.28,<4" \
        "conan>=2,<3" \
        ninja \
    && rm -rf /var/lib/apt/lists/*

COPY . .

RUN conan profile detect --force \
    && conan remote add algogators-agxx https://conan.cloudsmith.io/algogators/agxx/ --force \
    && conan install . \
        --output-folder=build \
        --build=missing \
        -s build_type=Release \
        -o with_api=False \
        -o with_worker=True \
        -o with_tests=False \
    && cmake -S . -B build \
        -DCMAKE_TOOLCHAIN_FILE=build/Release/generators/conan_toolchain.cmake \
        -DCMAKE_BUILD_TYPE=Release \
        -DPRAXIS_BUILD_TESTS=OFF \
        -DPRAXIS_BUILD_APPS=ON \
        -DCMAKE_SUPPRESS_REGENERATION=ON \
    && cmake --build build --target praxis_main --parallel

FROM gcc:14-bookworm AS praxis

COPY --from=build /workspace/build/apps/praxis/praxis_main /usr/local/bin/praxis

ENTRYPOINT ["praxis"]
