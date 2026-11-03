#include <iostream>
#include <cstddef>
#include <cassert>

// 内存块头：空闲的时候，用来串成空闲链表
struct Block {
    Block* next;
};

class FixedPool {
public:
    /// @brief 构造固定大小内存池
    /// @param block_num 总共有多少块
    /// @param block_size 每一块【用户可用】的字节大小
    FixedPool(size_t block_num, size_t block_size)
    {
        // 块头大小
        const size_t block_header_size = sizeof(Block);

        // 内存对齐：向上对齐到指针宽度（64位系统8字节）
        const size_t align_size = alignof(void*);
        size_t usable_size = ((block_size + align_size - 1) / align_size) * align_size;

        // 完整一块总大小 = 块头 + 用户可用内存
        block_total_size_ = block_header_size + usable_size;
        block_count_ = block_num;

        // 一次性申请一大片连续内存
        start_mem_ = static_cast<char*>(::operator new(block_total_size_ * block_count_));
        free_list_ = nullptr;

        // 初始化：把所有块串成空闲链表
        char* p = start_mem_;
        for (size_t i = 0; i < block_count_; ++i) {
            Block* blk = reinterpret_cast<Block*>(p);
            blk->next = free_list_;
            free_list_ = blk;
            p += block_total_size_;
        }
    }

    ~FixedPool()
    {
        // 一次性释放整块内存，全部还给操作系统
        ::operator delete(start_mem_);
        start_mem_ = nullptr;
        free_list_ = nullptr;
    }

    // 分配内存：返回用户可用内存地址
    void* alloc()
    {
        if (free_list_ == nullptr) {
            return nullptr; // 池耗尽
        }
        Block* blk = free_list_;
        free_list_ = blk->next;

        // 跳过块头，返回用户可用区域
        return reinterpret_cast<char*>(blk) + sizeof(Block);
    }

    // 归还内存：传入 alloc 返回的用户指针
    void free(void* user_ptr)
    {
        if (user_ptr == nullptr) return;

        // 用户指针往前偏移，找到块头
        Block* blk = reinterpret_cast<Block*>(
            static_cast<char*>(user_ptr) - sizeof(Block)
        );
        // 放回空闲链表头部
        blk->next = free_list_;
        free_list_ = blk;
    }

    // 查询信息
    size_t get_block_total_size() const { return block_total_size_; }
    size_t get_block_count() const { return block_count_; }

private:
    char* start_mem_ = nullptr;     // 整块内存起始地址
    Block* free_list_ = nullptr;    // 空闲链表头
    size_t block_total_size_ = 0;   // 单个块总大小（块头+可用）
    size_t block_count_ = 0;        // 总块数量
};

// ====================== 测试代码 ======================
struct TestObj {
    int a;
    double b;
    TestObj(int a_, double b_) : a(a_), b(b_) {
        std::cout << "TestObj construct: " << a << ", " << b << "\n";
    }
    ~TestObj() {
        std::cout << "TestObj destruct: " << a << ", " << b << "\n";
    }
};

/*int main()
{
    // 创建内存池：一共10块，每块用户可用空间放TestObj
    FixedPool pool(10, sizeof(TestObj));

    std::cout << "block total size = " << pool.get_block_total_size() << "\n";

    // 1. alloc 获取原始内存，placement new 构造对象
    void* raw = pool.alloc();
    TestObj* obj = new(raw) TestObj(100, 3.14);

    std::cout << "obj->a = " << obj->a << "\n";

    // 2. 手动调用析构函数，再归还内存池
    obj->~TestObj();
    pool.free(obj);

    // 再拿这块内存复用
    void* raw2 = pool.alloc();
    TestObj* obj2 = new(raw2) TestObj(200, 6.28);
    std::cout << "obj2->a = " << obj2->a << "\n";
    obj2->~TestObj();
    pool.free(obj2);

    // 批量测试
    void* arr[5];
    for (int i = 0; i < 5; ++i) {
        arr[i] = pool.alloc();
        std::cout << "alloc " << i << " ptr=" << arr[i] << "\n";
    }
    for (int i = 0; i < 5; ++i) {
        pool.free(arr[i]);
        std::cout << "free " << i << "\n";
    }

    return 0;
}
*/