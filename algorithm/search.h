#include<iostream>
#include<vector>
namespace bgs::search{
    //顺序查找
    int order_search(const std::vector<int>& input,int target){
        for(int i=0;i<input.size();i++){
            if(input[i]==target){
                return i;
            }
        }
        return -1;//未找到
    }
    //二分查找，要求容器有序
    int binary_search(const std::vector<int>& input,int target){
        int left=0;
        int right=input.size()-1;
        while(left<=right){
            int mid=(left+right)/2; 
            if(target==input[mid]){
                return mid;
            }
            if(target>input[mid]){
                left=mid+1;
            }
            else if(target<input[mid]){
                right=mid-1; 
            }
        }
        return -1;
    }

    //插值查找,要求容器有序
    int interpolation_search(const std::vector<int>& input,int target){
        int left=0;
        int right=input.size()-1;
        while(left<=right){
            // 先判断是否越界，防止mid算出来非法
            if (target < input[left] || target > input[right])
                break;
            // 区间所有元素相等
            if (input[left] == input[right])
            {
                return input[left] == target ? left : -1;
            }
            int mid=left+(target-input[left])*(right-left)/(input[right]-input[left]); 
            if(target==input[mid]){
                return mid;
            }
            if(target>input[mid]){
                left=mid+1;
            }
            else if(target<input[mid]){
                right=mid-1; 
            }
        }
        return -1;
    }

    //
}