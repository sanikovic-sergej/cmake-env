FROM ubuntu:24.04 AS base

ENV DEBIAN_FRONTEND=noninteractive

RUN apt update && apt install -y \
    build-essential \
    cmake \
    ninja-build \
    clang \
    clang-tidy \
    git \
    pkg-config \
    gdb \
    valgrind

WORKDIR /cpp_env
