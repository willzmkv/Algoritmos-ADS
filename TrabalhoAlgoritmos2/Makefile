CC      = gcc
CFLAGS  = -std=c17 -Wall -Wextra -Wpedantic -Iinclude
LDFLAGS = -lm

SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj

SRCS = $(SRC_DIR)/main.c \
       $(SRC_DIR)/entrada.c \
       $(SRC_DIR)/empresa.c \
       $(SRC_DIR)/calculos.c \
       $(SRC_DIR)/contracheque.c \
       $(SRC_DIR)/funcionario.c \
       $(SRC_DIR)/relatorios.c

OBJS = $(OBJ_DIR)/main.o \
       $(OBJ_DIR)/entrada.o \
       $(OBJ_DIR)/empresa.o \
       $(OBJ_DIR)/calculos.o \
       $(OBJ_DIR)/contracheque.o \
       $(OBJ_DIR)/funcionario.o \
       $(OBJ_DIR)/relatorios.o

ifeq ($(OS),Windows_NT)
    TARGET    = folha.exe
    MKDIR     = if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)
    CLEAN_CMD = if exist $(OBJ_DIR) rmdir /S /Q $(OBJ_DIR) & if exist $(TARGET) del /Q $(TARGET)
else
    TARGET    = folha
    MKDIR     = mkdir -p $(OBJ_DIR)
    CLEAN_CMD = rm -rf $(OBJ_DIR) $(TARGET)
endif

.PHONY: all clean debug

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(MKDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/main.o: $(SRC_DIR)/main.c $(INC_DIR)/config.h $(INC_DIR)/empresa.h $(INC_DIR)/entrada.h $(INC_DIR)/funcionario.h $(INC_DIR)/relatorios.h
$(OBJ_DIR)/entrada.o: $(SRC_DIR)/entrada.c $(INC_DIR)/entrada.h
$(OBJ_DIR)/empresa.o: $(SRC_DIR)/empresa.c $(INC_DIR)/empresa.h $(INC_DIR)/config.h $(INC_DIR)/entrada.h
$(OBJ_DIR)/calculos.o: $(SRC_DIR)/calculos.c $(INC_DIR)/calculos.h $(INC_DIR)/config.h
$(OBJ_DIR)/contracheque.o: $(SRC_DIR)/contracheque.c $(INC_DIR)/contracheque.h $(INC_DIR)/config.h $(INC_DIR)/empresa.h $(INC_DIR)/calculos.h $(INC_DIR)/entrada.h
$(OBJ_DIR)/funcionario.o: $(SRC_DIR)/funcionario.c $(INC_DIR)/funcionario.h $(INC_DIR)/config.h $(INC_DIR)/contracheque.h $(INC_DIR)/entrada.h
$(OBJ_DIR)/relatorios.o: $(SRC_DIR)/relatorios.c $(INC_DIR)/relatorios.h $(INC_DIR)/empresa.h $(INC_DIR)/funcionario.h $(INC_DIR)/contracheque.h $(INC_DIR)/config.h $(INC_DIR)/entrada.h

debug:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) -DDEBUG -g" all

clean:
	$(CLEAN_CMD)