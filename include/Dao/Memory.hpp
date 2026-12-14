#ifndef BPT_MEMORYRIVER_HPP
#define BPT_MEMORYRIVER_HPP

#include <fstream>
#include <ios>
#include <vector>

using std::fstream;
using std::ifstream;
using std::ofstream;
using std::string;

template <class T>
class MemoryRiver {
private:
  fstream file;
  string file_name;
  int sizeofT = sizeof(T);

public:
  MemoryRiver() = default;
  MemoryRiver(const string& file_name);
  ~MemoryRiver();

  // 在文件末尾写入类对象t，并返回写入的位置索引index
  long write(const T& t);
  // 返回可写入的合适位置
  long write_pos();
  // 写入文件开头数据结构的总数
  void write_cnt_(int& num);
  // 用t的值更新位置索引index对应的对象
  void update(const T& t, const long& index);
  // 读出位置索引index对应的T对象的值并赋值给t
  void read(T& t, const long& index);
  // 读出文件开头数据结构的总数
  void read_cnt_(int& num);
  // 数组式移动，index 是绝对偏移位置
  void Insert(const long& index, const T& t);
  void Delete(const long& index);
};

template <class T>
MemoryRiver<T>::MemoryRiver(const string& file_name) {
  this->file_name = file_name;
  file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
  if (!file) {
    std::ofstream tmp(file_name, std::ios::binary);
    tmp.close();
    file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
  }
}

template <class T>
MemoryRiver<T>::~MemoryRiver() {
  file.flush();
  file.close();
}

template <class T>
long MemoryRiver<T>::write(const T& t) {
  file.clear();
  file.seekp(0, std::ios::end);
  long idx = file.tellp();
  file.write(reinterpret_cast<const char*>(&t), sizeofT);
  return idx;
}

template <class T>
long MemoryRiver<T>::write_pos() {
  file.clear();
  file.seekp(0, std::ios::end);
  return file.tellp();
}

template <class T>
void MemoryRiver<T>::write_cnt_(int& num) {
  file.clear();
  file.seekp(0);
  file.write(reinterpret_cast<char*>(&num), sizeof(int));
}
template <class T>
void MemoryRiver<T>::update(const T& t, const long& index) {
  file.clear();
  file.seekp(index);
  file.write(reinterpret_cast<const char*>(&t), sizeofT);
}
template <class T>
void MemoryRiver<T>::read(T& t, const long& index) {
  file.clear();
  file.seekg(index);
  file.read(reinterpret_cast<char*>(&t), sizeofT);
}
template <class T>
void MemoryRiver<T>::read_cnt_(int& num) {
  num = 0;
  file.clear();
  file.seekg(0);
  file.read(reinterpret_cast<char*>(&num), sizeof(int));
}

template <class T>
void MemoryRiver<T>::Insert(const long& index, const T& t) {
  file.clear();
  int n = 0;
  file.seekg(0);
  file.read(reinterpret_cast<char*>(&n), sizeof(int));
  if (!file) {
    n = 0;
    file.clear();
  }
  long length = sizeof(int) + (long)n * sizeofT - index;
  std::vector<char> buffer(length);
  if (length > 0) {
    file.clear();
    file.seekg(index);
    file.read(buffer.data(), length);
    file.clear();
    file.seekp(index + sizeofT);
    file.write(buffer.data(), length);
  }
  file.clear();
  file.seekp(index);
  file.write(reinterpret_cast<const char*>(&t), sizeofT);

  n += 1;
  file.seekp(0);
  file.write(reinterpret_cast<char*>(&n), sizeof(int));
  file.clear();
}
template <class T>
void MemoryRiver<T>::Delete(const long& index) {
  file.clear();
  int n = 0;
  file.seekg(0);
  file.read(reinterpret_cast<char*>(&n), sizeof(int));
  if (!file) {
    n = 0;
    file.clear();
  }
  long length = sizeof(int) + (long)(n - 1) * sizeofT - index;
  std::vector<char> buffer(length);
  if (length > 0) {
    file.clear();
    file.seekg(index + sizeofT);
    file.read(buffer.data(), length);
    file.clear();
    file.seekp(index);
    file.write(buffer.data(), length);
  }
  file.clear();
  n -= 1;
  file.seekp(0);
  file.write(reinterpret_cast<char*>(&n), sizeof(int));
}

#endif  // BPT_MEMORYRIVER_HPP
