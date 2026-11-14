// ============================================================================
// 文件名：tinyXML2.cpp
//
// 说明：
//   本文件是一份“参考性示例代码”，用于演示 tinyxml2 库的常用接口写法，
//   以及这些接口各自的作用。代码以“管理一批用户（user）”为例，完整覆盖了
//   XML 的四大基本操作：
//
//     1. 写入（写 XML 文件）
//     2. 读取（读 XML 文件并解析）
//     3. 修改（更新节点、新增节点、删除节点）
//     4. 保存（把内存中的文档落盘）
//
//   为了让读者能对照接口名学习，本文所有 tinyxml2 接口调用处都配有中文注释，
//   说明“这个接口是干什么的、什么时候用、返回什么、参数是什么”。
//
// tinyxml2 核心概念（先建立整体认识，再看代码会轻松很多）：
//
//   * XMLDocument —— 表示“一整份 XML 文档”的对象。一切操作都围绕它展开：
//     通过它加载文件、创建节点、保存文件、获取根元素等。
//
//   * XMLElement  —— 表示文档中的“元素节点”，例如 <user>、<name>、<type>。
//     它是 tinyxml2 里使用频率最高的类，负责读写属性、读写文本、查找子元素。
//
//   * XMLAttribute —— 表示某个元素上的“属性”，例如 <user id="1"> 中的 id="1"。
//
//   * XMLNode     —— 所有节点类型的基类（元素、文本、注释、声明等），
//     提供 InsertEndChild / DeleteChild 等通用节点操作。
//
//   * XML_SUCCESS —— tinyxml2 的“操作成功”返回值。几乎所有接口都返回
//     XMLError 枚举，只有等于 XML_SUCCESS 才代表成功。
//
// 接口速查（按本文件出现顺序）：
//
//   XMLDocument 类：
//     NewDeclaration()   创建 XML 声明节点（<?xml ...?>），返回 XMLNode*
//     NewElement(name)   创建指定名称的元素节点，返回 XMLElement*
//     InsertEndChild(p)  把节点 p 追加为当前节点的最后一个子节点
//     SaveFile(path)     把文档保存到文件，返回 XMLError
//     LoadFile(path)     从文件加载文档，返回 XMLError
//     RootElement()      返回文档的根元素，返回 XMLElement*
//     ErrorStr()         返回最近一次错误的文字描述
//     DeleteChild(p)     从文档中删除指定子节点并释放其内存
//
//   XMLElement 类：
//     FirstChildElement(name) 取第一个匹配名称的子元素（可省略 name）
//     NextSiblingElement(name) 取下一个匹配名称的兄弟元素
//     InsertNewChildElement(name) 新建一个子元素并自动挂到当前元素上
//     SetAttribute(name, value) 设置属性（字符串 / 整数 / 布尔）
//     FindAttribute(name)    查找属性，找不到返回 nullptr
//     QueryIntAttribute(name, &v)  把属性值解析为 int 并写出
//     QueryBoolAttribute(name, &v) 把属性值解析为 bool 并写出
//     SetText(text)          设置元素的文本内容
//     GetText()              获取元素的文本内容，无文本返回 nullptr
//     Name()                 返回元素自己的标签名
//
// 编译 / 运行提示：
//   tinyxml2 是“单头文件 + 单源文件”的库，把 tinyxml2.h / tinyxml2.cpp
//   一起加入工程即可，无需额外链接库。本示例会生成 users.xml 文件，
//   并演示修改前、修改后两次读取的结果。
// ============================================================================

#include <tinyxml2.h>

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// User 结构体：和 XML 中的 <user> 元素一一对应，方便在 C++ 对象与 XML 之间转换。
struct User {
    int id;            // 对应 <user id="..."> 属性
    std::string name;  // 对应子元素 <name> 的文本
    std::string type;  // 对应子元素 <type> 的文本
    bool active;       // 对应 <user active="..."> 属性
};

namespace {

// ----------------------------------------------------------------------------
// readRequiredText —— 读取某个必需的子元素文本。
// ----------------------------------------------------------------------------
// 参数：
//   parent    父元素（例如一个 <user> 元素）
//   childName 要读取的子元素名（例如 "name"）
// 返回：
//   子元素的文本字符串；若子元素不存在或无文本，则抛出异常。
// ----------------------------------------------------------------------------
std::string readRequiredText(const tinyxml2::XMLElement& parent,
                             const char* childName)
{
    // FirstChildElement：取 parent 下“第一个名为 childName 的子元素”。
    // 若找不到，返回 nullptr（nullptr 是 tinyxml2 里“未找到”的统一约定）。
    const auto* child = parent.FirstChildElement(childName);

    if (child == nullptr) {
        throw std::runtime_error(
            std::string("缺少子元素：") + childName);
    }

    // GetText：读取元素的文本内容。
    // 注意：若元素没有文本（比如 <name/> 或 <name></name>），返回 nullptr。
    const char* text = child->GetText();
    if (text == nullptr) {
        throw std::runtime_error(
            std::string("子元素没有文本：") + childName);
    }

    return std::string(text);
}

// ----------------------------------------------------------------------------
// findUserById —— 根据 id 属性查找 <user> 元素。
// ----------------------------------------------------------------------------
// 参数：
//   root     起始元素（通常是 <users> 根元素）
//   wantedId 要查找的 id 值
// 返回：
//   找到的 <user> 元素指针；找不到返回 nullptr。
// ----------------------------------------------------------------------------
tinyxml2::XMLElement* findUserById(tinyxml2::XMLElement& root, int wantedId)
{
    // FirstChildElement("user") 取第一个 <user>，之后用 NextSiblingElement
    // 在兄弟之间逐个向后推进，构成一个标准的“链表遍历”循环。
    for (auto* user = root.FirstChildElement("user");
         user != nullptr;
         user = user->NextSiblingElement("user")) {
        int id = 0;

        // QueryIntAttribute：把属性值解析成 int，写进 id 变量。
        // 返回 XML_SUCCESS 表示解析成功。这里同时满足“解析成功”且“值相等”才算命中。
        if (user->QueryIntAttribute("id", &id)
                == tinyxml2::XML_SUCCESS
            && id == wantedId) {
            return user;
        }
    }

    return nullptr;
}

// ----------------------------------------------------------------------------
// appendUser —— 在 root 下新建一个 <user> 元素（含属性与子元素）。
// ----------------------------------------------------------------------------
void appendUser(tinyxml2::XMLElement& root, const User& user)
{
    // InsertNewChildElement：一步完成“新建元素 + 挂到当前元素末尾”。
    // 相当于 NewElement + InsertEndChild 的组合，返回新元素的指针。
    auto* userElement = root.InsertNewChildElement("user");
    if (userElement == nullptr) {
        throw std::runtime_error("创建 user 元素失败");
    }

    // SetAttribute：给元素设置属性。
    // tinyxml2 提供多种重载，整数 / 布尔会自动转成字符串存进 XML。
    userElement->SetAttribute("id", user.id);
    userElement->SetAttribute("active", user.active);

    // 在 <user> 下继续创建 <name>、<type> 两个子元素。
    auto* nameElement = userElement->InsertNewChildElement("name");
    auto* typeElement = userElement->InsertNewChildElement("type");

    if (nameElement == nullptr || typeElement == nullptr) {
        throw std::runtime_error("创建 user 子元素失败");
    }

    // SetText：设置元素的文本内容。
    // 传入的 C 字符串会被复制到文档内部，因此不必担心 user.name 生命周期问题。
    nameElement->SetText(user.name.c_str());
    typeElement->SetText(user.type.c_str());
}

// ----------------------------------------------------------------------------
// writeUsers —— 把一组 User 写入 XML 文件。
// ----------------------------------------------------------------------------
void writeUsers(const char* filePath, const std::vector<User>& users)
{
    // XMLDocument：新建一份空文档，后续所有写入都围绕它进行。
    tinyxml2::XMLDocument document;

    // NewDeclaration：创建 XML 声明节点（<?xml version="1.0" ...?>）。
    // 它不是必需项，但规范做法是写在文件最前面。
    document.InsertEndChild(document.NewDeclaration());

    // NewElement：创建名为 "users" 的元素节点（此时还未挂到文档上）。
    auto* root = document.NewElement("users");
    if (root == nullptr) {
        throw std::runtime_error("创建根元素失败");
    }

    // InsertEndChild：把 root 追加为文档的最后一个子节点，即成为根元素。
    document.InsertEndChild(root);

    for (const auto& user : users) {
        appendUser(*root, user);
    }

    // SaveFile：把内存中的文档序列化并保存到磁盘文件。
    // 返回 XML_SUCCESS 表示保存成功；失败时用 ErrorStr() 获取具体原因。
    if (document.SaveFile(filePath) != tinyxml2::XML_SUCCESS) {
        throw std::runtime_error(
            std::string("保存 XML 失败：") + document.ErrorStr());
    }
}

// ----------------------------------------------------------------------------
// readUsers —— 从 XML 文件读取并解析出 User 列表。
// ----------------------------------------------------------------------------
std::vector<User> readUsers(const char* filePath)
{
    tinyxml2::XMLDocument document;

    // LoadFile：从磁盘加载 XML 文件并解析成内存中的 DOM 树。
    // 返回 XML_SUCCESS 表示加载且解析成功；失败用 ErrorStr() 输出原因。
    if (document.LoadFile(filePath) != tinyxml2::XML_SUCCESS) {
        throw std::runtime_error(
            std::string("加载 XML 失败：") + document.ErrorStr());
    }

    // RootElement：返回文档的根元素（本示例中是 <users>）。
    // 若文档为空（无根元素），返回 nullptr。
    auto* root = document.RootElement();
    if (root == nullptr) {
        throw std::runtime_error("XML 中没有根元素");
    }

    // Name：返回元素自身的标签名，用于校验根元素是否符合预期。
    if (std::string(root->Name()) != "users") {
        throw std::runtime_error(
            std::string("根元素应为 users，实际为：") + root->Name());
    }

    std::vector<User> users;

    // 用 FirstChildElement + NextSiblingElement 遍历所有 <user> 子元素。
    for (auto* userElement = root->FirstChildElement("user");
         userElement != nullptr;
         userElement = userElement->NextSiblingElement("user")) {

        // FindAttribute：按名称查找属性，返回 XMLAttribute*。
        // 它只负责“是否存在”，不做类型转换；找不到返回 nullptr。
        const auto* idAttribute = userElement->FindAttribute("id");
        if (idAttribute == nullptr) {
            throw std::runtime_error("user 缺少 id 属性");
        }

        // QueryIntAttribute：把属性值转成整数。
        // 这里用 idAttribute->Name() 拿到属性名，效果和直接写 "id" 一样，
        // 目的是同时演示 XMLAttribute 的 Name() 接口。
        int id = 0;
        if (userElement->QueryIntAttribute(idAttribute->Name(), &id)
            != tinyxml2::XML_SUCCESS) {
            throw std::runtime_error("id 属性不是合法整数");
        }

        // QueryBoolAttribute：把属性值转成布尔。
        // 支持 "true"/"false"（也兼容 0/1），解析失败返回非 XML_SUCCESS。
        bool active = false;
        if (userElement->QueryBoolAttribute("active", &active)
            != tinyxml2::XML_SUCCESS) {
            throw std::runtime_error("user 缺少合法的 active 属性");
        }

        users.push_back(User{
            id,
            readRequiredText(*userElement, "name"),
            readRequiredText(*userElement, "type"),
            active
        });
    }

    return users;
}

// ----------------------------------------------------------------------------
// modifyUsers —— 修改 XML：更新节点、新增节点、删除节点后保存。
// ----------------------------------------------------------------------------
void modifyUsers(const char* filePath)
{
    tinyxml2::XMLDocument document;

    if (document.LoadFile(filePath) != tinyxml2::XML_SUCCESS) {
        throw std::runtime_error(
            std::string("加载 XML 失败：") + document.ErrorStr());
    }

    auto* root = document.RootElement();
    if (root == nullptr) {
        throw std::runtime_error("XML 中没有根元素");
    }

    // 更新：把编号为 1 的用户状态改为停用，并修改其 name 文本。
    auto* firstUser = findUserById(*root, 1);
    if (firstUser != nullptr) {
        // SetAttribute 覆盖同名属性，实现“更新属性”。
        firstUser->SetAttribute("active", false);

        auto* nameElement = firstUser->FirstChildElement("name");
        if (nameElement == nullptr) {
            throw std::runtime_error("编号 1 的用户缺少 name");
        }

        // SetText 覆盖原文本，实现“更新文本”。
        nameElement->SetText("沛沛（更新后）");
    }

    // 新增：追加一个新用户。
    appendUser(*root, User{3, "小红", "普通用户", true});

    // 删除：把编号为 2 的用户从文档中移除。
    auto* userToDelete = findUserById(*root, 2);
    if (userToDelete != nullptr) {
        // DeleteChild：从父节点移除子节点，并负责释放该子节点及其后代的内存。
        // 调用后 userToDelete 指针即失效，不可再使用。
        root->DeleteChild(userToDelete);
    }

    if (document.SaveFile(filePath) != tinyxml2::XML_SUCCESS) {
        throw std::runtime_error(
            std::string("保存修改后的 XML 失败：") + document.ErrorStr());
    }
}

// ----------------------------------------------------------------------------
// printUsers —— 在控制台打印用户列表（与 tinyxml2 无关，纯辅助输出）。
// ----------------------------------------------------------------------------
void printUsers(const std::vector<User>& users)
{
    for (const auto& user : users) {
        std::cout << "编号：" << user.id
                  << "，姓名：" << user.name
                  << "，类型：" << user.type
                  << "，状态：" << (user.active ? "正常" : "停用")
                  << '\n';
    }
}

} // namespace

int main()
{
    constexpr const char* filePath = "users.xml";

    try {
        const std::vector<User> initialUsers{
            {1, "沛沛", "VIP", true},
            {2, "小明", "普通用户", true}
        };

        // 第一步：写文件。
        writeUsers(filePath, initialUsers);

        // 第二步：读回并打印（修改前）。
        std::cout << "--- 修改前 ---\n";
        printUsers(readUsers(filePath));

        // 第三步：修改（更新 / 新增 / 删除）。
        modifyUsers(filePath);

        // 第四步：再次读回并打印（修改后），验证修改是否生效。
        std::cout << "\n--- 修改后 ---\n";
        printUsers(readUsers(filePath));
    }
    catch (const std::exception& error) {
        // 所有 tinyxml2 失败都被上层封装成了 std::runtime_error，
        // 这里统一捕获并输出错误信息。
        std::cerr << "程序出错：" << error.what() << '\n';
        return 1;
    }

    return 0;
}
