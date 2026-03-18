CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
TARGET   = compress
SRCS     = src/main.cpp src/huffman.cpp

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)

test: $(TARGET)
	./$(TARGET) encode test/sample.txt test/out.huff
	./$(TARGET) decode test/out.huff test/restored.txt
	diff test/sample.txt test/restored.txt && echo "✓ Encode/decode round-trip passed"
