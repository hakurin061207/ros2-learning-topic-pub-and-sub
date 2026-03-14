#include "QApplication"
#include "QLabel"
#include "QString"
#include "rclcpp/rclcpp.hpp"
#include "status_interfaces/msg/system_status.hpp"

using SystemStatus = status_interfaces::msg::SystemStatus;

class SysStatusDisplay : public rclcpp::Node
{
    private:
    rclcpp::Subscription<SystemStatus>::SharedPtr subscriber_;
    QLabel* label_ ;
    public:
        SysStatusDisplay(const std::string name):Node(name)
        {
            label_ = new QLabel();
            subscriber_=this->create_subscription<SystemStatus>("sys_status",10,[&](const SystemStatus::SharedPtr msg)->void
            {
                label_->setText(get_qstr_from_msg(msg));
                
            });
            label_->setText(get_qstr_from_msg(std::make_shared<SystemStatus>()));
            label_->show();
        }
        QString get_qstr_from_msg(const SystemStatus::SharedPtr msg)
        {
            std::stringstream show_str;
            show_str<<
                    "===============状态可视化工具==============\n"<<
                    "主机名字\t:\t "<<msg->host_name<<"\ts\n"<<
                    "数据时间\t:\t "<<msg->stamp.sec<<"\ts\n"<<
                    "CPU使用率\t:\t "<<msg->cpu_percent<<"\ts\n"<<
                    "内存使用率\t:\t "<<msg->memory_percent<<"\ts\n"<<
                    "内存总大小\t:\t "<<msg->memory_total<<"\ts\n"<<
                    "剩余可用内存\t:\t "<<msg->memory_available<<"\ts\n"<<
                    "网络发送量\t:\t "<<msg->net_recv<<"\ts\n"<<
                    "网络接受量\t:\t "<<msg->net_sent<<"\ts\n"<<
                    "=========================================";
            
            return QString::fromStdString(show_str.str());
        }
};
int main(int argc,char** argv)
{
    rclcpp::init(argc,argv);
    QApplication app(argc,argv);
    auto node = std::make_shared<SysStatusDisplay>("sys_status_display");
    std::thread spin_thread([node]()->void{
        rclcpp::spin(node);
    });
    spin_thread.detach();
    app.exec();
    return 0;
}