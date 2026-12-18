#include <algorithm>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

const int CAP = 300; // 一块最多存多少个block
const int INTMAX = 2147483647;
struct entry {
    char index[65];
    int val;
    bool operator<(const entry &t) const {
        int result = std::strcmp(index, t.index);
        if (result != 0)
            return (result < 0);
        else
            return val < t.val;
    }
};

struct block {
    int pre;         // 上一块的偏移，空指针为-1
    int next;        // 下一块的偏移，空指针为-1
    int size;        // 记录数量
    entry data[CAP]; // 块内的有序记录
};

class blockList {
  private:
    std::fstream file;
    std::string fileName;
    int blockCnt = 0;
    block readBlock(int p);              // 读取偏移为p的block
    void writeBlock(int p, block &temp); // 将block写入偏移为p的位置
    int newBlock();                      // 在结尾建立新的block，返回这个block的偏移
    void cut(int p);                     // 块满时执行cut，拆分为两个新块
  public:
    blockList(std::string fileName);
    void insert(std::string, int);
    void del(std::string index, int val);
    ~blockList() {
        file.close();
    };
    std::vector<int> find(std::string index);
};

block blockList::readBlock(int p) {
    file.seekg(p);
    block temp;
    file.read(reinterpret_cast<char *>(&temp), sizeof(block));
    return temp;
}

void blockList::writeBlock(int p, block &temp) {
    file.seekp(p);
    file.write(reinterpret_cast<char *>(&temp), sizeof(block));
}

int blockList::newBlock() {
    file.seekp(0, std::ios::end);
    int p = file.tellp();
    block temp = {-1, -1, 0};
    file.write(reinterpret_cast<char *>(&temp), sizeof(block));
    return p;
}

void blockList::cut(int p) {
    block b = readBlock(p);
    int mid = b.size / 2;
    block nb{};
    nb.pre = p;
    nb.next = b.next;
    nb.size = b.size - mid;
    for (int i = mid; i < b.size; ++i)
        nb.data[i - mid] = b.data[i];
    b.size = mid;
    int np = newBlock();
    b.next = np;
    if (nb.next != -1) {
        file.seekp(nb.next);
        file.write(reinterpret_cast<char *>(&np), sizeof(int));
    }
    writeBlock(p, b);
    writeBlock(np, nb);
}

blockList::blockList(std::string fileName) : fileName(fileName) {
    file.open(fileName, std::ios::in | std::ios::out | std::ios::binary);
    if (!file.is_open()) {
        file.clear();
        file.open(fileName, std::ios::out | std::ios::binary); // 没有文件就创建空文件
        file.close();
        file.open(fileName, std::ios::in | std::ios::out | std::ios::binary);
    }
    file.seekg(0, std::ios::end);
    if (file.tellg()) {
        return;
    }
    file.seekp(0);
    block temp = {-1, -1, 0};
    file.write(reinterpret_cast<char *>(&temp), sizeof(block));
}

void blockList::insert(std::string index, int val) {
    entry e = {};
    std::strncpy(e.index, index.c_str(), 65);
    e.val = val;
    int p = 0;
    block temp = readBlock(p);
    while (temp.next != -1 && temp.size > 0 && temp.data[temp.size - 1] < e) {
        p = temp.next;
        temp = readBlock(p);
    }
    if (temp.size < CAP) {
        auto it = std::lower_bound(temp.data, temp.data + temp.size, e);
        int pos = it - temp.data;
        block b;
        for (int i = 0; i < pos; ++i) {
            b.data[i] = temp.data[i];
        }
        for (int i = temp.size; i > pos; --i) {
            b.data[i] = temp.data[i - 1];
        }
        b.data[pos] = e;
        b.next = temp.next;
        b.pre = temp.pre;
        b.size = temp.size + 1;
        writeBlock(p, b);
    } else {
        cut(p);
        temp = readBlock(p);
        if (temp.data[temp.size - 1] < e) {
            p = temp.next;
            temp = readBlock(p);
        }
        auto it = std::lower_bound(temp.data, temp.data + temp.size, e);
        int pos = it - temp.data;
        block b;
        for (int i = 0; i < pos; ++i) {
            b.data[i] = temp.data[i];
        }
        for (int i = temp.size; i > pos; --i) {
            b.data[i] = temp.data[i - 1];
        }
        b.data[pos] = e;
        b.next = temp.next;
        b.pre = temp.pre;
        b.size = temp.size + 1;
        writeBlock(p, b);
    }
}
std::vector<int> blockList::find(std::string index) {
    entry e1, e2;
    std::strncpy(e1.index, index.c_str(), 65);
    std::strncpy(e2.index, index.c_str(), 65);
    e1.val = 0;
    e2.val = INTMAX;
    int leftp = 0;
    block leftBlock = readBlock(leftp);
    while (leftBlock.next != -1 && leftBlock.size > 0 && leftBlock.data[leftBlock.size - 1] < e1) {
        leftp = leftBlock.next;
        leftBlock = readBlock(leftp);
    }
    int rightp = leftp;
    block rightBlock = readBlock(rightp);
    int gap = 0;
    while (rightBlock.next != -1 && rightBlock.size > 0 && rightBlock.data[rightBlock.size - 1] < e2) {
        gap++;
        rightp = rightBlock.next;
        rightBlock = readBlock(rightp);
    }
    if (gap == 0) {
        auto it1 = std::lower_bound(leftBlock.data, leftBlock.data + leftBlock.size, e1);
        auto it2 = std::upper_bound(leftBlock.data, leftBlock.data + leftBlock.size, e2);
        std::vector<int> vec = {};
        for (; it1 < it2; ++it1) {
            vec.push_back(it1->val);
        }
        return vec;
    } else {
        auto it1 = std::lower_bound(leftBlock.data, leftBlock.data + leftBlock.size, e1);
        auto it2 = std::upper_bound(rightBlock.data, rightBlock.data + rightBlock.size, e2);
        std::vector<int> vec = {};
        for (; it1 < leftBlock.data + leftBlock.size; ++it1) {
            vec.push_back(it1->val);
        }
        leftp = leftBlock.next;
        leftBlock = readBlock(leftp);
        for (; leftp != rightp; leftp = leftBlock.next, leftBlock = readBlock(leftp)) {
            for (int i = 0; i < leftBlock.size; ++i) {
                vec.push_back(leftBlock.data[i].val);
            }
        }
        for (auto it = rightBlock.data; it < it2; ++it) {
            vec.push_back(it->val);
        }
        return vec;
    }
}

void blockList::del(std::string index, int val) {
    entry e = {};
    std::strncpy(e.index, index.c_str(), 65);
    e.val = val;
    int p = 0;
    block temp = readBlock(p);
    while (temp.next != -1 && temp.size > 0 && temp.data[temp.size - 1] < e) {
        p = temp.next;
        temp = readBlock(p);
    }
    auto it = std::lower_bound(temp.data, temp.data + temp.size, e);
    if (it == temp.data + temp.size) {
        return;
    }
    if (!(it->index == index && it->val == val)) {
        return;
    }
    if (temp.size > 1) {
        for (; it < temp.data + temp.size - 1; ++it) {
            *it = *(it + 1);
        }
        temp.size--;
        writeBlock(p, temp);
    } else {
        if (temp.next != -1 && temp.pre != -1) {
            int nextp = temp.next;
            file.seekp(nextp);
            file.write(reinterpret_cast<char *>(&temp.pre), sizeof(int));
            int prep = temp.pre;
            file.seekp(prep + sizeof(int));
            file.write(reinterpret_cast<char *>(&temp.next), sizeof(int));
        }
        if (temp.next == -1 && temp.pre == -1) {
            temp.size = 0;
            writeBlock(p, temp);
        }
        if (temp.next != -1 && temp.pre == -1) {
            int nextp = temp.next;
            block nextBlock = readBlock(nextp);
            nextBlock.pre = -1;
            writeBlock(0, nextBlock);
            int nextnextp = nextBlock.next;
            if (nextnextp == -1)
                return;
            file.seekp(nextnextp);
            int x = 0;
            file.write(reinterpret_cast<char *>(&x), sizeof(int));
        }
        if (temp.next == -1 && temp.pre != -1) {
            int prep = temp.pre;
            file.seekp(prep + sizeof(int));
            file.write(reinterpret_cast<char *>(&temp.next), sizeof(int));
        }
    }
}

int main() {
    blockList file("book");
    int n = 0;
    std::cin >> n;
    for (int i = 0; i < n; ++i) {
        std::string command;
        std::cin >> command;
        if (command == "insert") {
            std::string index;
            int val;
            std::cin >> index >> val;
            file.insert(index, val);
        }
        if (command == "find") {
            std::string index;
            std::cin >> index;
            std::vector<int> v = file.find(index);
            if (v.empty()) {
                std::cout << "null\n";
            } else {
                for (auto i = v.begin(); i != v.end(); ++i) {
                    std::cout << *i << ' '; 
                }
                std::cout << '\n';
            }
        }
        if (command == "delete") {
            std::string index;
            int val;
            std::cin >> index >> val;
            file.del(index, val);
        }
    }
}