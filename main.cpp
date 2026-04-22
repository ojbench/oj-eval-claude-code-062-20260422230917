#include <iostream>
#include <string>
#include "MemoryRiver.hpp"

// Define a simple struct for testing the template
struct TestData {
    int a;
    double b;
    char c;

    TestData() : a(0), b(0.0), c('0') {}
    TestData(int a_, double b_, char c_) : a(a_), b(b_), c(c_) {}
};

int main() {
    // Create a MemoryRiver instance for TestData with 2 info integers
    MemoryRiver<TestData, 2> river("data.bin");

    // Initialize the file
    river.initialise();

    // Write some test data
    TestData data1(42, 3.14, 'X');
    TestData data2(123, 2.71, 'Y');

    int index1 = river.write(data1);
    int index2 = river.write(data2);

    // Update the first data
    data1.a = 999;
    river.update(data1, index1);

    // Read the data back
    TestData readData;
    river.read(readData, index1);

    // Output the results to stdout
    std::cout << "First data: " << readData.a << " " << readData.b << " " << readData.c << std::endl;

    river.read(readData, index2);
    std::cout << "Second data: " << readData.a << " " << readData.b << " " << readData.c << std::endl;

    // Write some info values
    river.write_info(100, 1);
    river.write_info(200, 2);

    // Read the info values back
    int info1, info2;
    river.get_info(info1, 1);
    river.get_info(info2, 2);

    std::cout << "Info values: " << info1 << " " << info2 << std::endl;

    return 0;
