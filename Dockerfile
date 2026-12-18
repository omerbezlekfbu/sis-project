# Dockerfile for the Student Information System (C++ CLI application)
#
# Multi-stage build:
#   1. build   - compiles the program with CMake, g++ and libpqxx-dev
#   2. runtime - small image that only contains the program and the
#                runtime libraries it needs

# ---------- 1. Build stage ----------
FROM ubuntu:26.04 AS build

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        build-essential \
        cmake \
        pkg-config \
        libpqxx-dev \
        libpq-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src

COPY CMakeLists.txt ./
COPY include/ include/
COPY src/ src/

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --parallel

# ---------- 2. Runtime stage ----------
FROM ubuntu:26.04

# libpqxx is linked statically (see CMakeLists.txt), so only libpq is needed
RUN apt-get update \
    && apt-get install -y --no-install-recommends libpq5 \
    && rm -rf /var/lib/apt/lists/*

# Run as a normal user instead of root
RUN useradd --create-home --shell /usr/sbin/nologin sis

COPY --from=build /src/build/sis /usr/local/bin/sis

USER sis

ENTRYPOINT ["sis"]
CMD ["help"]
