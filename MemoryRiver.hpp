#ifndef BPT_MEMORYRIVER_HPP
#define BPT_MEMORYRIVER_HPP

#include <fstream>
#include <string>

using std::string;
using std::fstream;
using std::ifstream;
using std::ofstream;

template<class T, int info_len = 2>
class MemoryRiver {
private:
    fstream file;
    string file_name;
    int sizeofT = sizeof(T);

    // Helper method to open file for reading and writing
    void openFile() {
        file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
        if (!file.is_open()) {
            // If file doesn't exist or can't be opened for r/w, try to create it
            file.open(file_name, std::ios::out | std::ios::binary);
            file.close();
            file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);

            // Initialize with zeros if it's a new file
            if (file.tellg() == 0) {
                int tmp = 0;
                for (int i = 0; i < info_len; ++i) {
                    file.write(reinterpret_cast<char *>(&tmp), sizeof(int));
                }
                file.flush();
            }
        }
    }

    // Helper method to close file
    void closeFile() {
        if (file.is_open()) {
            file.close();
        }
    }

public:
    MemoryRiver() = default;

    MemoryRiver(const string& file_name) : file_name(file_name) {}

    void initialise(string FN = "") {
        if (FN != "") file_name = FN;
        file.open(file_name, std::ios::out | std::ios::binary);
        int tmp = 0;
        for (int i = 0; i < info_len; ++i)
            file.write(reinterpret_cast<char *>(&tmp), sizeof(int));
        file.close();
    }

    // Read the value of the n-th int and assign it to tmp, 1-based
    void get_info(int &tmp, int n) {
        if (n > info_len || n <= 0) return;

        openFile();
        // Seek to the position of the n-th int (after the header)
        file.seekg((n - 1) * sizeof(int));
        file.read(reinterpret_cast<char *>(&tmp), sizeof(int));
        closeFile();
    }

    // Write tmp to the position of the n-th int, 1-based
    void write_info(int tmp, int n) {
        if (n > info_len || n <= 0) return;

        openFile();
        // Seek to the position of the n-th int (after the header)
        file.seekp((n - 1) * sizeof(int));
        file.write(reinterpret_cast<char *>(&tmp), sizeof(int));
        file.flush();
        closeFile();
    }

    // Write object t at an appropriate position in the file, and return the index
    // The index can be the starting position of the object
    int write(T &t) {
        openFile();

        // Move to the end of the file
        file.seekp(0, std::ios::end);

        // Get the current position (this will be our index)
        int index = file.tellp();

        // Write the object
        file.write(reinterpret_cast<char *>(&t), sizeof(T));
        file.flush();

        closeFile();

        return index;
    }

    // Update the object at index with the value of t
    void update(T &t, const int index) {
        openFile();

        // Seek to the index position
        file.seekp(index);

        // Write the updated object
        file.write(reinterpret_cast<char *>(&t), sizeof(T));
        file.flush();

        closeFile();
    }

    // Read the object at index and assign its value to t
    void read(T &t, const int index) {
        openFile();

        // Seek to the index position
        file.seekg(index);

        // Read the object
        file.read(reinterpret_cast<char *>(&t), sizeof(T));

        closeFile();
    }

    // Delete the object at index (no space reclamation needed)
    void Delete(int index) {
        // Since no space reclamation is required, we don't need to do anything
        // The space will just be unused
        return;
    }
};


#endif //BPT_MEMORYRIVER_HPP