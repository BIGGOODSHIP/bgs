#include<iostream>

/*这是一个固定内存池的头文件，
*实现了基本的固定内存池类，
*通过alloc和free接口来操作一块预先
*向操作系统申请好的内存，然后实现
*内存管理
*
*
*       2026/9/24
*
*/
struct Block{
    Block* next;
};

class FixedPool{
    private:
        Block* head_list_=nullptr;              // 空闲链表头指针
        char*  start_mem_=nullptr;              // 整块内存起始地址
        size_t block_count_=0;                  // 单个块总大小 = 块头 + 用户可用
        size_t block_total_size_=0;             //总共多少块block

    public:
    FixedPool(size_t block_num,size_t block_size){
        const size_t block_header_size=sizeof(Block);
        const size_t align_size=alignof(void*);
        const size_t block_usable_size=((block_size+align_size-1)/align_size)*align_size;

        block_total_size_=block_header_size+block_usable_size;
        block_count_=block_num;

        start_mem_=static_cast<char*>(::operator new(block_total_size_*block_count_));
        head_list_=nullptr;

        char* p = start_mem_;
        for(int i=0;i<block_count_;i++){
            Block* blk=reinterpret_cast<Block*>(p);
            blk->next=head_list_;
            head_list_=blk;
            p=p+block_total_size_;
        }
    }
    ~FixedPool(){
        ::operator delete(start_mem_);
        start_mem_ = nullptr;
        head_list_ = nullptr;
    }

    void* alloc(){
        //std::cout << "head_list_ = " << head_list_ << std::endl; 调试用
        if(head_list_==nullptr){
            return nullptr ;
        }
        Block* blk=head_list_;
        head_list_=blk->next;

        return reinterpret_cast<char*>(blk) + sizeof(Block);
        
    }

    void free(void* user_ptr){
        if(user_ptr==nullptr){
            return;
        }
        Block* blk=reinterpret_cast<Block*>(static_cast<char*>(user_ptr)-sizeof(Block));
        blk->next=head_list_;
        head_list_=blk;

    }

    size_t get_block_total_size() const { return block_total_size_; }
    size_t get_block_count() const { return block_count_; }

};