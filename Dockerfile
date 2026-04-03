# 使用最新的 Ubuntu 24.04 LTS (內建 Clang 18)
FROM ubuntu:24.04

# 避免安裝過程中的互動提示
ENV DEBIAN_FRONTEND=noninteractive

# 安裝所有開發工具
# Ubuntu 24.04 的 'clang' 套件預設就是 v18
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    clang \
    clang-tidy \
    clang-format \
    cppcheck \
    lldb \
    && rm -rf /var/lib/apt/lists/*

# 設定預設編譯器
ENV CC=clang
ENV CXX=clang++

# 工作目錄
WORKDIR /app

# 預設指令
CMD ["/bin/bash"]