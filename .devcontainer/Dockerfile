FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    build-essential \
    # Explicitly add the compiler and debugger
    clang \
    lldb \
    clangd \
    cmake \
    ninja-build \
    git \
    && apt-get clean && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace