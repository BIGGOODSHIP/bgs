#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define BUF_MAX 1024
#define TOKEN_MAX 100

// 关键字表，严格按照实验文档顺序
char *rwtab[] = {
    "main", "if", "then", "while", "do", "static", "int", "double", "struct",
    "break", "else", "long", "switch", "case", "typedef", "char", "return",
    "const", "float", "short", "continue", "for", "void", "default", "sizeof", "define"
};
// 关键字数量
const int KEY_CNT = sizeof(rwtab)/sizeof(rwtab[0]);

char buffer[BUF_MAX];    // 预处理之后的源字符串缓冲区
char token[TOKEN_MAX];   // 存放当前单词字符串
int syn;                 // 单词种别码
double sum;              // 存放数值常量
int ptr = 0;             // 全局扫描指针

/**
 * @brief 预处理函数：去换行、回车、tab，合并空格，删除/* */
 /* src:原始输入字符串，dst：输出清洗后的字符串
 */
void preProcess(char *src, char *dst)
{
    int i = 0, j = 0;
    int inComment = 0;  // 标记是否处于注释内
    while(src[i] != '\0')
    {
        if(inComment)
        {
            // 注释内，寻找 */ 结束注释
            if(src[i] == '*' && src[i+1] == '/')
            {
                inComment = 0;
                i += 2;
            }
            else
            {
                i++;
            }
            continue;
        }
        // 检测注释开始 /*
        if(src[i] == '/' && src[i+1] == '*')
        {
            inComment = 1;
            i += 2;
            continue;
        }
        // 剔除回车、换行、制表符
        if(src[i] == '\r' || src[i] == '\n' || src[i] == '\t')
        {
            // 替换为空格，后续合并
            src[i] = ' ';
        }
        // 多个连续空格合并成单个空格
        if(src[i] == ' ')
        {
            if(j>0 && dst[j-1] == ' ')
            {
                i++;
                continue;
            }
        }
        dst[j++] = src[i++];
    }
    dst[j] = '\0';
}

/**
 * @brief 查找关键字，匹配成功返回对应种别码，否则返回25（标识符ID）
 */
int searchKey(char *tk)
{
    for(int k=0; k<KEY_CNT; k++)
    {
        if(strcmp(tk, rwtab[k]) == 0)
        {
            return k+1; // 关键字种别码从1开始
        }
    }
    return 25; // ID标识符
}

/**
 * @brief 扫描子程序：从buffer读取一个单词，填充syn token sum
 */
void scan()
{
    int p = 0;
    char ch;
    memset(token, 0, sizeof(token));
    sum = 0.0;
    syn = -1;

    // 跳过空格
    while(buffer[ptr] == ' ')
        ptr++;

    ch = buffer[ptr];
    if(ch == '\0')
    {
        syn = 0; // 标记结束
        return;
    }

    // 1. 字母开头：标识符 / 关键字
    if(isalpha(ch))
    {
        while(isalpha(buffer[ptr]) || isdigit(buffer[ptr]))
        {
            token[p++] = buffer[ptr++];
        }
        token[p] = '\0';
        syn = searchKey(token);
        return;
    }
    // 2. 数字开头，支持指数形式 e/E
    else if(isdigit(ch))
    {
        int hasE = 0;
        while(isdigit(buffer[ptr]))
        {
            token[p++] = buffer[ptr++];
        }
        // 识别指数部分 e/E
        if(buffer[ptr] == 'e' || buffer[ptr] == 'E')
        {
            token[p++] = buffer[ptr++];
            if(buffer[ptr] == '+' || buffer[ptr] == '-')
            {
                token[p++] = buffer[ptr++];
            }
            while(isdigit(buffer[ptr]))
            {
                token[p++] = buffer[ptr++];
            }
        }
        token[p] = '\0';
        sum = atof(token);
        syn = 26; // NUM数字常量
        return;
    }
    // 3. 运算符、界符，优先判断双字符符号
    else
    {
        switch(ch)
        {
            case '+': syn=27; token[0]='+'; token[1]='\0'; ptr++; break;
            case '-': syn=28; token[0]='-'; token[1]='\0'; ptr++; break;
            case '*': syn=29; token[0]='*'; token[1]='\0'; ptr++; break;
            case '/': syn=30; token[0]='/'; token[1]='\0'; ptr++; break;
            case ':':
                if(buffer[ptr+1] == '=')
                {
                    syn=32; strcpy(token, ":="); ptr+=2;
                }
                else
                {
                    syn=31; token[0]=':'; token[1]='\0'; ptr++;
                }
                break;
            case '<':
                if(buffer[ptr+1] == '>')
                {
                    syn=34; strcpy(token, "<>"); ptr+=2;
                }
                else if(buffer[ptr+1] == '=')
                {
                    syn=35; strcpy(token, "<="); ptr+=2;
                }
                else
                {
                    syn=33; token[0]='<'; token[1]='\0'; ptr++;
                }
                break;
            case '>':
                if(buffer[ptr+1] == '=')
                {
                    syn=37; strcpy(token, ">="); ptr+=2;
                }
                else
                {
                    syn=36; token[0]='>'; token[1]='\0'; ptr++;
                }
                break;
            case '=': syn=38; token[0]='='; token[1]='\0'; ptr++; break;
            case ';': syn=41; token[0]=';'; token[1]='\0'; ptr++; break;
            case '(': syn=42; token[0]='('; token[1]='\0'; ptr++; break;
            case ')': syn=43; token[0]=')'; token[1]='\0'; ptr++; break;
            case '#': syn=0; token[0]='#'; token[1]='\0'; ptr++; break;
            default:
                printf("【错误】识别到非法字符：%c\n", ch);
                ptr++;
                syn = -1;
                break;
        }
        return;
    }
}

int main()
{
    char rawInput[BUF_MAX];
    printf("===== 词法分析程序（带预处理）=====\n");
    printf("请输入源程序字符串，以#结束输入：\n");
    // 读取全部输入
    fgets(rawInput,BUF_MAX, stdin);

    // 步骤1：预处理
    preProcess(rawInput, buffer);
    printf("\n------预处理后的字符串------\n");
    printf("%s\n", buffer);
    printf("------词法分析结果（二元组）------\n");

    ptr = 0;
    while(1)
    {
        scan();
        if(syn == 0) // 输入结束
            break;
        if(syn == 26)
        {
            // 数字，输出sum
            printf("(%d, %.2f)\n", syn, sum);
        }
        else
        {
            printf("(%d, \"%s\")\n", syn, token);
        }
    }
    return 0;
}
