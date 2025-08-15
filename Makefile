CXX = g++
CXXFLAGS = -std=c++17 -g -Wall -I. -Isrc/encryptDecrypt -Isrc/fileHandling -Isrc/processManagement

MAIN_TARGET = encrypt_decrypt
CRYPTION_TARGET = cryption

MAIN_SRC = main.cpp \
           src/processManagement/processManagement.cpp \
           src/fileHandling/IO.cpp \
           src/fileHandling/ReadEnv.cpp \
           src/encryptDecrypt/cryption.cpp

CRYPTION_SRC = src/encryptDecrypt/cryptionMain.cpp \
               src/encryptDecrypt/cryption.cpp \
               src/fileHandling/IO.cpp \
               src/fileHandling/ReadEnv.cpp

MAIN_OBJ = $(MAIN_SRC:.cpp=.o)
CRYPTION_OBJ = $(CRYPTION_SRC:.cpp=.o)

all: $(MAIN_TARGET) $(CRYPTION_TARGET)

$(MAIN_TARGET): $(MAIN_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(CRYPTION_TARGET): $(CRYPTION_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(MAIN_OBJ) $(CRYPTION_OBJ) $(MAIN_TARGET) $(CRYPTION_TARGET)

.PHONY: clean all