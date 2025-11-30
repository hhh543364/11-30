#define _CRT_SECURE_NO_WARNINGS 1
#include <iostream>
#include <cstring>
#include <exception>
using namespace std;

class MyString {
public:
    // 静态常量：表示未找到
    static const size_t npos;

    // 1. 构造函数
    // 默认构造
    MyString(const char* str = "") {
        // 计算字符串长度
        _size = strlen(str);
        // 容量初始化：至少为1（存'\0'），此处简化为_size（实际可优化为15等固定值）
        _capacity = _size == 0 ? 1 : _size;
        // 分配内存（+1用于存'\0'）
        _str = new char[_capacity + 1];
        // 拷贝字符串
        strcpy(_str, str);
    }

    // 重复字符构造
    MyString(size_t n, char c) {
        _size = n;
        _capacity = n;
        _str = new char[_capacity + 1];
        // 填充n个c
        memset(_str, c, n);
        // 末尾置'\0'
        _str[_size] = '\0';
    }

    // 2. 拷贝构造（深拷贝）
    MyString(const MyString& s) {
        _size = s._size;
        _capacity = s._capacity;
        _str = new char[_capacity + 1];
        strcpy(_str, s._str);
    }

    // 3. 赋值运算符重载（深拷贝）
    MyString& operator=(const MyString& s) {
        // 防止自赋值
        if (this != &s) {
            // 释放原有内存
            delete[] _str;
            // 拷贝新内容
            _size = s._size;
            _capacity = s._capacity;
            _str = new char[_capacity + 1];
            strcpy(_str, s._str);
        }
        return *this;
    }

    // 4. 析构函数
    ~MyString() {
        delete[] _str;
        _str = nullptr;
        _size = 0;
        _capacity = 0;
    }

    // 5. 基础查询接口
    size_t size() const { return _size; }
    size_t capacity() const { return _capacity; }
    bool empty() const { return _size == 0; }

    // 6. 元素访问接口
    char& operator[](size_t pos) {
        // 简化版检查：实际可抛异常
        if (pos >= _size) {
            throw out_of_range("MyString::operator[]: pos out of range");
        }
        return _str[pos];
    }

    const char& operator[](size_t pos) const {
        if (pos >= _size) {
            throw out_of_range("MyString::operator[]: pos out of range");
        }
        return _str[pos];
    }

    char& front() { return _str[0]; }
    const char& front() const { return _str[0]; }
    char& back() { return _str[_size - 1]; }
    const char& back() const { return _str[_size - 1]; }

    // 7. 修改操作接口
    // 扩容接口（核心辅助函数）
    void reserve(size_t n) {
        if (n > _capacity) {
            char* newStr = new char[n + 1];
            strcpy(newStr, _str);
            delete[] _str;
            _str = newStr;
            _capacity = n;
        }
    }

    void resize(size_t n, char c = '\0') {
        if (n < _size) {
            // 缩小：直接截断，置'\0'
            _size = n;
            _str[_size] = '\0';
        }
        else if (n > _size) {
            // 扩大：先扩容，再填充c
            reserve(n);
            for (size_t i = _size; i < n; i++) {
                _str[i] = c;
            }
            _size = n;
            _str[_size] = '\0';
        }
    }

    MyString& operator+=(char c) {
        if (_size == _capacity) {
            // 扩容策略：翻倍（实际可优化为1.5倍）
            reserve(_capacity == 0 ? 1 : _capacity * 2);
        }
        _str[_size++] = c;
        _str[_size] = '\0';
        return *this;
    }

    MyString& operator+=(const char* str) {
        size_t len = strlen(str);
        if (_size + len > _capacity) {
            reserve(_size + len);
        }
        strcat(_str, str);
        _size += len;
        return *this;
    }

    MyString& append(const MyString& s) {
        return *this += s._str;
    }

    // 插入字符（简化版：在pos位置插入c）
    void insert(size_t pos, char c) {
        if (pos > _size) {
            throw out_of_range("MyString::insert: pos out of range");
        }
        if (_size == _capacity) {
            reserve(_capacity * 2);
        }
        // 从后往前移动字符
        for (size_t i = _size; i > pos; i--) {
            _str[i] = _str[i - 1];
        }
        _str[pos] = c;
        _size++;
        _str[_size] = '\0';
    }

    // 删除字符（简化版：从pos开始删除n个字符）
    void erase(size_t pos, size_t n = npos) {
        if (pos > _size) {
            throw out_of_range("MyString::erase: pos out of range");
        }
        // 计算实际要删除的长度
        size_t len = n == npos ? _size - pos : n;
        // 从pos+len位置往前覆盖
        for (size_t i = pos; i < _size - len; i++) {
            _str[i] = _str[i + len];
        }
        _size -= len;
        _str[_size] = '\0';
    }

    // 8. 字符串操作接口
    MyString substr(size_t pos, size_t n = npos) const {
        if (pos > _size) {
            throw out_of_range("MyString::substr: pos out of range");
        }
        size_t len = n == npos ? _size - pos : n;
        MyString sub;
        sub.reserve(len);
        for (size_t i = 0; i < len; i++) {
            sub._str[i] = _str[pos + i];
        }
        sub._size = len;
        sub._str[sub._size] = '\0';
        return sub;
    }

    size_t find(const char* str, size_t pos = 0) const {
        if (pos > _size) {
            return npos;
        }
        // 调用C库函数strstr
        const char* ret = strstr(_str + pos, str);
        if (ret == nullptr) {
            return npos;
        }
        return ret - _str;
    }

    // 重载<<运算符，便于输出
    friend ostream& operator<<(ostream& os, const MyString& s) {
        os << s._str;
        return os;
    }

private:
    char* _str;
    size_t _size;
    size_t _capacity;
};

// 初始化静态常量
const size_t MyString::npos = -1;

// 测试模拟实现的MyString
void test_MyString() {
    MyString s1("hello");
    cout << "s1: " << s1 << ", size: " << s1.size() << ", capacity: " << s1.capacity() << endl;

    MyString s2(5, 'a');
    cout << "s2: " << s2 << endl;

    s1 += ' ';
    s1 += "world";
    cout << "s1 after append: " << s1 << endl;

    s1.insert(5, 'x');
    cout << "s1 after insert: " << s1 << endl;

    s1.erase(5, 1);
    cout << "s1 after erase: " << s1 << endl;

    MyString sub = s1.substr(6, 5);
    cout << "substr: " << sub << endl;

    size_t pos = s1.find("world");
    cout << "find 'world' at: " << pos << endl;
}

int main() {
    test_MyString();
    return 0;
}