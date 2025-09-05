#pragma once
#include <iostream>
#include <ctime>

#include <json/json.h>
#include <sstream>
#include <memory>
#include <random>
#include <string>
#include <sstream>
#include <iomanip>
#include <atomic>
namespace tewrpc
{
/*简单的日志宏编写*/
#define INFO 0
#define DEBUG 1
#define ERROR 2
#define DefaultLevel 1
#define LOG(level, format, ...)                                                             \
    do                                                                                      \
    {                                                                                       \
        if (level < DefaultLevel)                                                           \
            break;                                                                          \
        time_t t = time(NULL);                                                              \
        struct tm *ltm = localtime(&t);                                                     \
        char str[32] = {0};                                                                 \
        strftime(str, 31, "%H:%M:%S", ltm);                                                 \
        fprintf(stdout, "[%s:%s:%d] " format "\n", str, __FILE__, __LINE__, ##__VA_ARGS__); \
    } while (0);
#define InfoLog(format, ...) LOG(INFO, format, ##__VA_ARGS__)
#define DebugLog(format, ...) LOG(DEBUG, format, ##__VA_ARGS__)
#define ErrLog(format, ...) LOG(ERROR, format, ##__VA_ARGS__)

    class JSON
    {
        /*json序列化与反序列化*/
        public:
        static bool Serialization(const Json::Value &val, std::string &dest)
        {
            // 序列化接口StreamWriter的工厂类
            Json::StreamWriterBuilder swb;
            // 序列化接口StreamWriter
            std::unique_ptr<Json::StreamWriter> sw(swb.newStreamWriter());
            // 通过序列化接口中的Write接口进行序列化
            std::stringstream ss;
            int ret = sw->write(val, &ss);
            if (ret != 0)
            {
                std::cout << "json序列化失败\n";
                return false;
            }
            //std::cout << "json序列化成功\n";
            dest = ss.str();
            return true;
        }

        static bool Deserialization(const std::string &str, Json::Value &val)
        {
            // 反序列化接口CharReaderBuilder的工厂类
            Json::CharReaderBuilder crb;
            // 序列化接口CharReader
            std::unique_ptr<Json::CharReader> cr(crb.newCharReader());
            // 通过序列化接口中的parse接口进行反序列化
            std::string err;
            bool ret = cr->parse(str.c_str(), str.c_str() + str.size(), &val, &err);
            if (ret == false)
            {
                std::cout << "json反序列化失败:" << err << std::endl;
                return false;
            }
            //std::cout << "json反序列化成功\n";
            return true;
        }
    }; 
    class UUID
    {

    public:
        // uuid 由8位一字节的数字以及一个8字节的序列化构成，不过都需要以16进制形式展示
        static std::string Uuid()
        {
            std::stringstream ss;
            // 1cl.首先构造一个机器随机数生成对象
            std::random_device rd;
            // 2.再以机器随机数为种子构建伪随机数对象
            std::mt19937 generator(rd());
            // 3.再构建限定随机数范围对象
            std::uniform_int_distribution<int> distribution(0, 255);
            // 4.生成8个1字节的随机数，每个随机数转换为16进制
            for (int i = 0; i < 8; i++)
            {
                if (i == 4 || i == 6)
                    ss << "-";
                ss << std::setw(2) << std::setfill('0') << std::hex << distribution(generator);
                // 每一个随机数都要转换为16进制，并且有2个间距，不足的用0补位 如果随机数是1 则转换位16进制位01
            }
            // 5.再生成一个8字节的序列号，用静态变量，每次函数结束都不会修改变化
            static std::atomic<size_t> seq(0);
            size_t st = seq.fetch_add(1); // 每次序号都递增
            // 将该8字节的序号，每一个字节转换为16进制
            // 00 00 00 00 00 00 00 01
            ss << "-";
            for (int i = 7; i > 0; i--)
            {
                if (i == 5)
                    ss << "-";
                ss << std::setw(2) << std::setfill('0') << std::hex << ((st >> (i * 8)) & 0xFF); // 获取一个字节的数
                // 每一个随机数都要转换为16进制，并且有2个间距，不足的用0补位 如果随机数是1 则转换位16进制位01
            }
            return ss.str();
        }
    };
}
