#include <iostream>
#include <cstdio>
using namespace std;

//定义抽象基类IMotor
class IMotor {
public:
    //设置电机输出力/电流
    virtual void SetOutput(int current) = 0;
    //读取电机当前转速
    virtual int GetSpeed() = 0;
    //刷新电机状态（控制周期）
    virtual void Update() = 0;
    //           防止派生类对象内存泄漏
    virtual ~IMotor() {}
};

//派生类DJIMotor（大疆硬件电机），继承抽象基类IMotor
class DJIMotor : public IMotor {
public:
    //模拟CAN总线发送报文
    void SetOutput(int current) override {
        printf("[CAN BUS] ID: 0x201, Send Current: %d\n", current);
    }

    int GetSpeed() override {
        return 1000;
    }
    void Update() override {}
};

//物理仿真电机
class SimMotor : public IMotor {
private:
    int velocity_ = 0;
    const int resistance_ = 50;

public:

    void SetOutput(int current) override {
      
        input_current_ = current;
    }

    int GetSpeed() override {
        return velocity_;
    }

    void Update() override {
      
        int new_vel = velocity_ + (input_current_ - resistance_);
        velocity_ = new_vel > 0 ? new_vel : 0;
    }

private:
    //存储输入的电流，供Update计算
    int input_current_ = 0;
};

//无视硬件类型
void TestMotor(IMotor* motor) {
    motor->SetOutput(500);
    motor->Update();
    cout << "Current Motor Speed: " << motor->GetSpeed() << " rpm" << endl;
    if (dynamic_cast<SimMotor*>(motor)) { 
        cout << "--- 仿真电机多次刷新状态（模拟物理惯性）---" << endl;
        for (int i = 0; i < 3; i++) {
            motor->Update();
            cout << "第" << i+1 << "次刷新后速度: " << motor->GetSpeed() << " rpm" << endl;
        }
    }
    cout << "-------------------------" << endl;
}

// 主函数
int main() {
  
    IMotor* dji_motor = new DJIMotor();  // 大疆
    IMotor* sim_motor = new SimMotor();  // 物理仿真

    cout << "测试大疆硬件电机：" << endl;
    TestMotor(dji_motor);

    cout << "测试物理仿真电机：" << endl;
    TestMotor(sim_motor);
    delete dji_motor;
    delete sim_motor;

    return 0;
}
