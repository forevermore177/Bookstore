#pragma once
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <vector>

#include "../Utils/Common.h"
#include "Memory.hpp"
template <std::size_t maxlen>
class idx_loc {
public:
  char idx[maxlen];
  long location = 0;

  idx_loc() {
    BOOKSTORE::char_init(maxlen, idx);
  }
  idx_loc(const char index[], const long& loc) : location(loc) {
    BOOKSTORE::char_copy(maxlen, idx, index);
  }

  friend std::string get_idx(const idx_loc<maxlen>& t) {
    return BOOKSTORE::ctos(t.idx);
  }
};

constexpr std::size_t tmp_block_bytes = 16384;

template <class T>
std::string get_idx(const T&);
// to do
// add funciton to each class that need

template <class T>
constexpr int tmp_head = (sizeof(int) + alignof(T) - 1) / alignof(T) * alignof(T);

template <class T>
constexpr int tmp_maxvolume = (tmp_block_bytes - tmp_head<T>) / sizeof(T);

template <class T>
constexpr int tmp_remaining = tmp_block_bytes - tmp_head<T> - tmp_maxvolume<T> * sizeof(T);

template <class T>
class block {
public:
  int volume = 0;
  T data[tmp_maxvolume<T>];
  char padding[tmp_remaining<T>] = {};

  block() = default;
  block(const T& single_data) {
    data[0] = single_data;
    volume = 1;
  }

  bool isfull() {
    return volume == tmp_maxvolume<T>;
  }

  T smallest() {
    assert(volume > 0);
    return data[0];
  }

  void insert(const T& single_data) {
    if (volume == 0) {
      data[0] = single_data;
      volume++;
      return;
    }
    int l = 0, r = volume - 1;
    int ans = 0;
    while (l <= r) {
      int mid = l + (r - l) / 2;
      if (single_data > data[mid]) {
        ans = mid + 1;
        l = mid + 1;
      }
      else {
        r = mid - 1;
      }
    }
    for (int j = volume; j > ans; j--) {
      data[j] = data[j - 1];
    }
    data[ans] = single_data;
    volume++;
  }
};

template <class T, std::size_t maxlen>
class SuperFile {
private:
  MemoryRiver<idx_loc<maxlen>> idx_file;
  MemoryRiver<block<T>> data_file;

  int read_cnt() {
    int n;
    idx_file.read_cnt_(n);
    return n;
  }

  std::string get_idx_at(int i) {
    idx_loc<maxlen> target;
    idx_file.read(target, sizeof(int) + (long)i * sizeof(idx_loc<maxlen>));
    return get_idx(target);
  }

  long cmp_find_pos(int cnt, const std::string& key) {
    int idx = BOOKSTORE::bin_search_l(0, cnt - 1, key, [&](int i) { return get_idx_at(i); });
    if (idx < 0) idx = 0;
    return sizeof(int) + (long)idx * sizeof(idx_loc<maxlen>);
  }
  long cmp_insert_pos(int cnt, const std::string& key) {
    int idx = BOOKSTORE::bin_search_r(0, cnt - 1, key, [&](int i) { return get_idx_at(i); });
    if (idx < 0) idx = 0;
    return sizeof(int) + (long)idx * sizeof(idx_loc<maxlen>);
  }

  void init_(const T& single_data) {
    block<T> firstblock(single_data);
    int num = 1;
    idx_file.write_cnt_(num);
    long write_loc = data_file.write(firstblock);
    std::string s = get_idx(single_data);
    char ch[maxlen];
    BOOKSTORE::s_tochar(maxlen, ch, s);
    idx_loc<maxlen> firstidx(ch, write_loc);
    idx_file.update(firstidx, sizeof(int));
  }

  void block_insert_front(const long& pos, const long& stloc, const T& single_data,
                          block<T>& oldblock) {
    std::string s = get_idx(single_data);
    char ch[maxlen];
    BOOKSTORE::s_tochar(maxlen, ch, s);
    idx_loc<maxlen> new_idx(ch, stloc);
    idx_file.update(new_idx, pos);
    oldblock.insert(single_data);
    data_file.update(oldblock, stloc);
  }

  void block_insert_mid(const long& st_loc, const T& single_data, block<T>& oldblock) {
    oldblock.insert(single_data);
    data_file.update(oldblock, st_loc);
  }

  void split_block(const long& pos, const long& block_loc, const T& single_data,
                   block<T>& oldblock) {
    block<T> newblock;
    oldblock.volume /= 2;
    newblock.volume = tmp_maxvolume<T> - oldblock.volume;
    for (int i = oldblock.volume; i < tmp_maxvolume<T>; i++) {
      newblock.data[i - oldblock.volume] = oldblock.data[i];
    }
    if (single_data > newblock.data[0]) {
      newblock.insert(single_data);
    }
    else {
      oldblock.insert(single_data);
    }

    std::string s_old = get_idx(oldblock.data[0]);
    std::string s_new = get_idx(newblock.data[0]);
    char old_ch[maxlen], new_ch[maxlen];
    BOOKSTORE::s_tochar(maxlen, old_ch, s_old);
    BOOKSTORE::s_tochar(maxlen, new_ch, s_new);
    idx_loc<maxlen> old_changed_idx(old_ch, block_loc);
    idx_loc<maxlen> new_changed_idx(new_ch, data_file.write_pos());
    idx_file.update(old_changed_idx, pos);
    idx_file.Insert(pos + sizeof(idx_loc<maxlen>), new_changed_idx);
    data_file.update(oldblock, block_loc);
    data_file.write(newblock);
  }

  void insert_mid(const long& pos, const T& single_data) {
    idx_loc<maxlen> target;
    idx_file.read(target, pos);
    block<T> curblock;
    data_file.read(curblock, target.location);
    std::string s = get_idx(single_data);

    if (BOOKSTORE::ctos(target.idx) > s) {
      if (curblock.isfull()) {
        split_block(pos, target.location, single_data, curblock);
      }
      else {
        block_insert_front(pos, target.location, single_data, curblock);
      }
    }
    else {
      if (curblock.isfull()) {
        split_block(pos, target.location, single_data, curblock);
      }
      else {
        block_insert_mid(target.location, single_data, curblock);
      }
    }
  }

  std::vector<T> find_read(const long& beg, const long& end, const std::string& key) {
    std::vector<T> vals;
    bool flag = false;
    for (long p = beg; p <= end; p += sizeof(idx_loc<maxlen>)) {
      idx_loc<maxlen> cur_i;
      idx_file.read(cur_i, p);
      block<T> cur_b;
      data_file.read(cur_b, cur_i.location);
      for (int i = 0; i < cur_b.volume; i++) {
        if (get_idx(cur_b.data[i]) == key) {
          vals.push_back(cur_b.data[i]);
          if (!flag) flag = true;
        }
        else if (flag) {
          break;
        }
      }
    }
    std::sort(vals.begin(), vals.end(), [](const T& a, const T& b) { return b > a; });
    return vals;
  }

  bool modify_read(const long& beg, const long& end, const T& newdata) {
    std::string s = get_idx(newdata);
    for (long p = beg; p <= end; p += sizeof(idx_loc<maxlen>)) {
      idx_loc<maxlen> cur_i;
      idx_file.read(cur_i, p);
      block<T> cur_b;
      data_file.read(cur_b, cur_i.location);
      for (int i = 0; i < cur_b.volume; i++) {
        if (get_idx(cur_b.data[i]) == s) {
          cur_b.data[i] = newdata;  // 直接覆盖，位置不变
          data_file.update(cur_b, cur_i.location);
          return true;
        }
      }
    }
    return false;
  }

  void delete_same(const long& beg, const long& end, const T& single_data) {
    bool flag = false;
    bool changed_min_idx = false;
    for (long p = beg; p <= end; p += sizeof(idx_loc<maxlen>)) {
      idx_loc<maxlen> cur_i;
      idx_file.read(cur_i, p);
      block<T> cur_b;
      data_file.read(cur_b, cur_i.location);
      for (int i = 0; i < cur_b.volume; i++) {
        if (cur_b.data[i] == single_data) {
          if (i == 0) changed_min_idx = true;
          cur_b.volume--;
          for (int j = i; j < cur_b.volume; j++) {
            cur_b.data[j] = cur_b.data[j + 1];
          }
          flag = true;
          break;
        }
      }
      if (flag) {
        if (cur_b.volume == 0) {
          idx_file.Delete(p);
        }
        else {
          if (changed_min_idx) {
            std::string s = get_idx(cur_b.data[0]);
            char ch[maxlen];
            BOOKSTORE::s_tochar(maxlen, ch, s);
            idx_loc<maxlen> new_cur_i(ch, cur_i.location);
            idx_file.update(new_cur_i, p);
          }
          data_file.update(cur_b, cur_i.location);
        }
        return;
      }
    }
  }

public:
  SuperFile() = default;
  SuperFile(const string& idx_name, const string& data_name)
      : idx_file(idx_name), data_file(data_name) {
  }

  void insert_(const T& newdata) {
    int cnt = read_cnt();
    if (cnt == 0) {
      init_(newdata);
      return;
    }
    std::string s = get_idx(newdata);
    long search_ans = cmp_insert_pos(cnt, s);
    insert_mid(search_ans, newdata);
  }

  std::vector<T> find_(const T& samekey) {
    std::vector<T> ans;
    int cnt = read_cnt();
    if (cnt == 0) return ans;
    std::string s = get_idx(samekey);
    long search_beg = cmp_find_pos(cnt, s);
    long search_end = cmp_insert_pos(cnt, s);
    return find_read(search_beg, search_end, s);
  }
  bool modify_(const T& newdata) {
    int cnt = read_cnt();
    if (cnt == 0) return false;
    std::string s = get_idx(newdata);
    long search_beg = cmp_find_pos(cnt, s);
    long search_end = cmp_insert_pos(cnt, s);
    return modify_read(search_beg, search_end, newdata);
  }

  void delete_(const T& olddata) {
    int cnt = read_cnt();
    if (cnt == 0) return;
    std::string s = get_idx(olddata);
    long search_beg = cmp_find_pos(cnt, s);
    long search_end = cmp_insert_pos(cnt, s);
    delete_same(search_beg, search_end, olddata);
  }
  void print_all() {
    int cnt = read_cnt();
    for (long p = (long)sizeof(int);
         p < (long)sizeof(int) + (long)cnt * (long)sizeof(idx_loc<maxlen>);
         p += (long)sizeof(idx_loc<maxlen>)) {
      idx_loc<maxlen> cur_i;
      idx_file.read(cur_i, p);
      block<T> cur_b;
      data_file.read(cur_b, cur_i.location);
      for (int i = 0; i < cur_b.volume; i++) {
        cur_b.data[i].print();
      }
    }
  }
};
