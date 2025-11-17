# Nome do compilador
CC = gcc

# Opções de compilação
CFLAGS = -g -Wall -Wextra
# O nome do programa final
TARGET = desafio_ds

# Pasta dos arquivos fonte
SRC_DIR = src
# Pasta dos arquivos objeto
BUILD_DIR = build

# Encontrar todos os arquivos .c na pasta src
SRCS = $(wildcard $(SRC_DIR)/*.c)
# Gerar os nomes dos arquivos objeto correspondentes na pasta build
OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

# Regra padrão para compilar o programa
all: $(BUILD_DIR) $(TARGET)

# Regra para linkar o programa
$(BUILD_DIR)/$(TARGET): $(OBJS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $^

# Regra para compilar os arquivos objeto
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

# Alvo clean para remover arquivos compilados
clean:
	rm -rf $(BUILD_DIR)

# Alvo run para executar o programa
run: all
	./$(BUILD_DIR)/$(TARGET)