#include<iostream>
#include<vector>

namespace bgs::algo_util{
    //归并排序工具函数，合并左右区间子序列到一个临时序列里，再覆盖原序列
    void merge(std::vector<int>& vec,int left,int mid,int right){
        int l_pos=left;//左序列起始位置
        int r_pos=mid+1;//右序列起始位置
        std::vector<int> temp;
        int pos=0;//临时序列的游标
        while(l_pos<=mid&&r_pos<=right){
            if(vec[l_pos]<=vec[r_pos]){
                temp.emplace_back(vec[l_pos++]);
            }
            else{
                temp.emplace_back(vec[r_pos++]);
            }
        }
        while(l_pos<=mid){temp.emplace_back(vec[l_pos++]);}
        while(r_pos<=right){temp.emplace_back(vec[r_pos++]);}
        //覆盖原序列
        for(int k = 0; k < temp.size(); ++k){
            vec[left + k] = temp[k];
        }
    }

    //用于快速排序的util函数
    int partition(std::vector<int>& vec,int left,int right){
        //选最左为枢轴
        int pivot=vec[left];
        while(left<right){
            // 右指针先动，找小于pivot的，填到左边坑
            while(left < right && vec[right] >= pivot){
                right--;
            }
            vec[left] = vec[right];
            // 左指针后动，找大于pivot的，填到右边坑
            while(left < right && vec[left] <= pivot){
                left++;
            }
            vec[right] = vec[left];
        }
        vec[left]=pivot;
        return left;
    }
}


namespace bgs::algo{
    //冒泡排序
    std::vector<int>& bubble_sort(std::vector<int>& vec){
        for(int i=0;i<vec.size();i++){
            for(int j=0;j<vec.size()-1-i;j++){
                if(vec[j]>vec[j+1]){
                    int temp=vec[j+1];
                    vec[j+1]=vec[j];
                    vec[j]=temp;
                }
            }
        }
        return vec;
    }

    //选择排序
    std::vector<int>& select_sort(std::vector<int>& vec){
        for(int i=0;i<vec.size()-1;i++){
            int min_index=i;
            for(int j=i+1;j<vec.size();j++){
                if(vec[j]<vec[min_index]){
                    min_index=j;
                }
            }
            std::swap(vec[i],vec[min_index]);
        }
        return vec;
    }

    //插入排序
    std::vector<int>& insert_sort(std::vector<int>& vec){
        for(int i=1;i<vec.size();i++){
            int key=vec[i];
            int j=i-1;
            while(j>=0&&vec[j]>key){
                vec[j+1]=vec[j];
                j--;
            }
            vec[j+1]=key;
        }
        return vec;
    }


    //归并排序
    void merge_sort(std::vector<int>& vec,int left,int right){
        //单元素，直接有序
        if(left>=right){
            return;
        }
        int mid=(left+right)/2;
        merge_sort(vec,left,mid);
        merge_sort(vec,mid+1,right);
        bgs::algo_util::merge(vec,left,mid,right);
        
    }

    //快速排序
    void quick_sort(std::vector<int>& vec,int left,int right){
        //单元素，直接有序
        if(left>=right){
            return;
        }
        int mid=bgs::algo_util::partition(vec,left,right);
        quick_sort(vec,left,mid-1);
        quick_sort(vec,mid+1,right);
    }














}
