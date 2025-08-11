#include <iostream>
#include <vector>
#include <memory>

class IConn
{
public:
    virtual ~IConn() = default;
    virtual IConn *clone() const = 0;
    virtual void send(std::string_view) = 0;
};

class TcpConn : public IConn
{
public:
    TcpConn() {}
    ~TcpConn() override = default;
    TcpConn *clone() const override {return new TcpConn(*this);}
    void send(std::string_view msg) override { std::cout << "TcpConn sending: " << msg << std::endl; }
};

class UdpConn : public IConn
{
public:
    UdpConn() {}
    ~UdpConn() override = default;
    UdpConn *clone() const override {return new UdpConn(*this);}
    void send(std::string_view msg) override { std::cout << "UdpConn sending: " << msg << std::endl; }
};

std::unique_ptr<IConn> make_conn(std::string_view proto) {
    if (proto == "tcp") {
        return std::make_unique<TcpConn>();
    } else if (proto == "udp") {
        return std::make_unique<UdpConn>();
    }
    return nullptr;
}

int main() {
    auto conn1 = make_conn("tcp");
    conn1->send("Hello, World!");
    auto conn2 = conn1->clone();
    conn2->send("Hello, Cloned World!");
    return 0;
}
