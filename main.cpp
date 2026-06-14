#include <Arduino.h>

/*
  ESP32 串口密码箱实验

  正确密码顺序：
  第一次发送：AA
  第二次发送：BB
  第三次发送：CC
  第四次发送：DD

  每次发送后需要换行。
  四次全部正确后，串口返回：密码正确
  任意一次错误，串口返回：密码错误，并从头开始。
*/

// 预设密码
String password[] = {"AA", "BB", "CC", "DD"};

// 当前输入到第几步
int stepIndex = 0;

// 密码总长度
const int passwordLength = 4;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("密码箱实验启动");
  Serial.println("请依次输入密码：AA BB CC DD");
  Serial.println("注意：每次只发送一个字符串，并且发送后换行");
}

void loop() {
  // 判断串口是否收到数据
  if (Serial.available() > 0) {
    // 读取一行字符串，直到遇到换行符
    String input = Serial.readStringUntil('\n');

    // 去掉回车、空格等多余字符
    input.trim();

    // 如果是空输入，不处理
    if (input.length() == 0) {
      return;
    }

    Serial.print("收到：");
    Serial.println(input);

    // 判断当前输入是否和对应位置的密码一致
    if (input == password[stepIndex]) {
      stepIndex++;

      // 如果四次全部输入正确
      if (stepIndex == passwordLength) {
        Serial.println("密码正确");

        // 密码验证完成后，从头开始，方便下一轮测试
        stepIndex = 0;
      }
    } 
    else {
      Serial.println("密码错误");

      // 任意一次错误，重新从第一位开始输入
      stepIndex = 0;
    }
  }
}