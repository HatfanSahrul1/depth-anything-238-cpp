FROM openvino/ubuntu22_dev:2024.2.0

ENV DEBIAN_FRONTEND=noninteractive

USER root

# ===============================
# Basic build tools
# ===============================
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    pkg-config \
    libgtk-3-dev \
    libavcodec-dev \
    libavformat-dev \
    libswscale-dev \
    libv4l-dev \
    libjpeg-dev \
    libpng-dev \
    libtiff-dev \
    libtbb-dev \
    && rm -rf /var/lib/apt/lists/*

# ===============================
# Build OpenCV 4.8.1 from source
# ===============================
WORKDIR /opt

RUN git clone --branch 4.8.1 https://github.com/opencv/opencv.git && \
    git clone --branch 4.8.1 https://github.com/opencv/opencv_contrib.git

WORKDIR /opt/opencv/build

RUN cmake .. \
    -D CMAKE_BUILD_TYPE=Release \
    -D CMAKE_INSTALL_PREFIX=/usr/local \
    -D OPENCV_EXTRA_MODULES_PATH=/opt/opencv_contrib/modules \
    -D WITH_TBB=ON \
    -D WITH_OPENMP=ON \
    -D WITH_V4L=ON \
    -D WITH_GTK=ON \
    -D BUILD_EXAMPLES=OFF \
    -D BUILD_TESTS=OFF \
    -D BUILD_PERF_TESTS=OFF && \
    make -j$(nproc) && \
    make install && \
    ldconfig

# ===============================
# OpenVINO environment
# ===============================
ENV OpenVINO_DIR=/opt/intel/openvino/runtime/cmake
ENV LD_LIBRARY_PATH=/opt/intel/openvino/runtime/lib/intel64:$LD_LIBRARY_PATH

# ===============================
# Workspace
# ===============================
WORKDIR /home/eros/da_ws/

CMD ["/bin/bash"]
