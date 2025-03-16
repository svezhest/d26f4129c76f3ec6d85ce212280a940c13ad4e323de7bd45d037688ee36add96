# Use Ubuntu with Clang
FROM ubuntu:22.04

# Install dependencies
RUN apt-get update && \
    apt-get install -y clang cmake make git g++ wget sudo && \
    rm -rf /var/lib/apt/lists/*

# Set working directory
WORKDIR /app

# Copy project files
COPY . .

# Build the project
RUN rm -rf build && mkdir build && \
    cd build && \
    CC=clang CXX=clang++ cmake .. && \
    cmake --build .

# Run tests with LeakSanitizer
CMD cd build && \
    LSAN_OPTIONS=detect_leaks=1:print_suppressions=false ./task-2-test && \
    LSAN_OPTIONS=detect_leaks=1:print_suppressions=false ./task-2-5-test && \
    LSAN_OPTIONS=detect_leaks=1:print_suppressions=false ./task-3-test
