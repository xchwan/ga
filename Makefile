# ===== 基本設定 =====
APP_NAME := my_app
IMAGE_NAME := poker_game
BUILD_DIR := build

DOCKER_RUN = docker run -it --rm --init \
	-v $(PWD):/app \
	-w /app \
	$(IMAGE_NAME)

# ===== Docker =====
docker-build:
	docker build -t $(IMAGE_NAME) .

docker-shell:
	$(DOCKER_RUN)

docker-rmi:
	@echo "正在移除映像檔 $(IMAGE_NAME)..."
	docker rmi -f $(IMAGE_NAME) || true

# ===== CMake =====
cmake:
	$(DOCKER_RUN) cmake -S . -B $(BUILD_DIR) \
		-DCMAKE_BUILD_TYPE=Debug \
		-DUSE_ASAN=ON \
		-DUSE_UBSAN=ON \
		-DCMAKE_EXPORT_COMPILE_COMMANDS=ON

build:
	$(DOCKER_RUN) cmake --build $(BUILD_DIR)

run:
	$(DOCKER_RUN) ./$(BUILD_DIR)/$(APP_NAME)

# ===== Code quality =====
format:
	$(DOCKER_RUN) cmake --build $(BUILD_DIR) --target format

tidy:
	$(DOCKER_RUN) cmake --build $(BUILD_DIR) --target tidy

cppcheck:
	$(DOCKER_RUN) cmake --build $(BUILD_DIR) --target cppcheck

# ===== Debug 指令 =====
debug-build:
	$(DOCKER_RUN) cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug
	$(DOCKER_RUN) cmake --build $(BUILD_DIR) --config Debug

debug:
	@echo "Starting LLDB in Docker..."
	docker run --rm -it \
		--cap-add=SYS_PTRACE \
		--security-opt seccomp=unconfined \
		-v $(shell pwd):/app \
		-w /app \
		$(IMAGE_NAME) \
		lldb $(APP_EXEC)

# ===== 一條龍 =====
all: docker-build cmake build run

clean:
	rm -rf $(BUILD_DIR)

clean-all:
	@echo "正在清理編譯目錄與過期容器..."
	rm -rf $(BUILD_DIR)
	docker container prune -f
	
# 同步更新 .PHONY
.PHONY: docker-build docker-shell docker-rmi cmake build run format tidy all clean