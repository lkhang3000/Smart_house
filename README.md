# DoorGuard — bản tích hợp thử nghiệm 1

## Mở và nạp
1. Giải nén, mở `door_guard/door_guard.ino` bằng Arduino IDE. Không mở/nạp từng tab.
2. Chọn ESP32 Dev Module, đúng COM. Cài board ESP32 và thư viện **PubSubClient**, **WiFiManager (tzapu)**. Preferences và WiFi có sẵn trong ESP32 core. Không cần ESP32Servo (servo dùng LEDC như bản gốc).
3. Đối chiếu toàn bộ dây trước khi cấp nguồn; pin map ở config.h. Buzzer dùng GPIO14 và active như bản đã test; LED xanh GPIO23 mới, qua điện trở 220–330 ohm xuống GND (GPIO23 → điện trở → anode LED, cathode → GND).
4. HC-SR04 ECHO nếu cấp 5V phải qua chia áp/level shifter xuống 3.3V. Servo nên cấp 5V phù hợp từ nguồn riêng, chung GND. Buzzer 5V hoặc dòng cao cần driver transistor; không lấy 5V vào GPIO. Biến trở, quang trở ADC phải trong 0–3.3V. Kiểm tra loại module 7 đoạn và mức logic.
5. Upload một lần. Serial Monitor 115200, New Line. Nếu có WiFi cũ, gõ CONFIG rồi Enter để buộc mở cổng cấu hình sau khi reboot. Không dùng CONFIG trong lúc đang demo bảo vệ vì reboot sẽ khởi tạo lại trạng thái.
6. Trên laptop/điện thoại khác gần ESP32, nối WiFi `DoorGuard-Setup`, mật khẩu thử nghiệm `DoorSetup12` (đổi trong config.h trước khi dùng thực tế). Mở http://192.168.4.1 → Configure WiFi. Chọn WiFi/hotspot, nhập mật khẩu và IP máy chạy Mosquitto (IPv4 từ ipconfig). Save. Sau khi kết nối thành công, thông tin WiFi lưu bởi WiFiManager, IP broker lưu qua Preferences.
7. Laptop chạy Node-RED và ESP32 phải chung mạng có giao tiếp nội bộ. Mosquitto lắng nghe 1883, Firewall cho phép mạng tin cậy. IP mặc định 192.168.1.3 chỉ là IP test trước đó, không cố định khi đổi mạng.
8. Serial hiện `Da ket noi MQTT va subscribe topic`. Mở Dashboard Main đang chạy, thử bật/tắt bảo vệ, còi, theo dõi khoảng cách. Flow Test Buzzer cũ dùng được; không cần kéo dây giữa tab test và Main.
9. Tắt/bật ESP32 để kiểm tra tự kết nối; đổi mạng bằng CONFIG hoặc khởi động khi mạng cũ không còn khả dụng. Portal chờ tối đa 180s; khi hết hạn vẫn chạy điều khiển cục bộ, có thể CONFIG lại. Portal chặn vòng lặp lúc khởi động, servo được lệnh đóng trước khi mở portal.

## GPIO
TRIG 26, ECHO 27, POT 34, servo 25, LDR 32, SDI 18, SCLK 19, LOAD 33, buzzer 14, LED xanh 23; LCD dự kiến SDA21/SCL22.

## Chức năng và quyết định tích hợp
- Nguồn: HC_SR04.ino (khoảng cách, ngưỡng 10–100 cm, các topic), HC_SR04_MQTT_Servo__1_(2).ino (servo 50Hz, xung 1000/1528us), control_buzzer.ino (active, TEST 1s, ON/OFF), ldr_7seg(1).ino (mức sáng 0–9, mã số và chân giữ nguyên).
- Thay ngưỡng servo cố định 4cm thành ngưỡng biến trở 10–100cm theo proposal và code HC_SR04. Mở sau 1s gần liên tục, đóng sau 3s xa liên tục (giữ thời gian đóng từ servo test). Chế độ bảo vệ: giữ servo ở vị trí đóng, 5s cảnh báo, 10s còi nếu vẫn gần. Nếu mất ECHO hoặc có khoảng trống lấy mẫu dài, hủy đếm để tránh suy luận sai từ mẫu cũ. Cần kiểm thử thực tế; servo chỉ phản ánh lệnh, không xác nhận khóa/cửa vật lý. Khi reboot mặc định chế độ bình thường và servo đóng; chế độ bảo vệ chưa lưu bền vững.
- TEST/ON/OFF điều khiển còi thủ công; OFF không tắt báo động bảo vệ đang có điều kiện kích hoạt. Không phát beep boot mặc định ở bản chung để tránh tiếng ngoài chức năng.
- LCD chưa có sketch thực tế, mặc định ENABLE_LCD=0. Muốn thử LCD I2C 16x2: kiểm tra địa chỉ và dây, cài thư viện LiquidCrystal_I2C tương thích init()/backlight(), sửa LCD_ADDRESS và ENABLE_LCD=1. Mặc định các thông báo in Serial, chưa hiển thị LCD thật.
- MQTT và WiFi dùng chung. Topic giữ nguyên: nhom10/cua/khoang-cach (số cm), nhom10/cua/nguong (số cm), nhom10/cua/bao-ve/lenh (true/false hoặc ON/OFF), nhom10/cua/coi/lenh (TEST/ON/OFF), nhom10/cua/coi/trang-thai (TEST/ON/TAT), nhom10/cua/servo/trang-thai (OPEN/CLOSED).
- Topic mới nhom10/cua/canh-bao (NEAR_5S), nhom10/cua/bao-ve/trang-thai (true/false). Các flow hiện tại không tự nhận hai topic mới nếu chưa subscribe. Chỉ chọn một cơ chế Telegram (logic cũ Node-RED hoặc topic NEAR_5S) để không gửi trùng. Chưa có các flow Node-RED mới nhất để đối chiếu Firebase/Telegram/chatbot/login. Main.json cũ có nút bảo vệ và thử còi đúng topic; phần Boolean(msg.payload) cần kiểm tra vì chuỗi "false" có thể thành true. Dashboard cũng chưa tự đồng bộ trạng thái thật khi tải lại. Không thay Main.json trong gói này.
- Mạng local MQTT không xác thực theo code test: chỉ dùng mạng tin cậy, không mở broker ra Internet; triển khai thật cần xác thực và phân quyền. Không đưa mật khẩu WiFi lên GitHub, xoá/đổi nếu đã commit.

## Kiểm tra còn thiếu
Bản tích hợp chưa compile bằng ESP32 toolchain và chưa nạp thử thật. Cần kiểm tra từng phần rồi hai chế độ, ngắt WiFi/MQTT, đổi WiFi/IP broker, LCD và nguồn servo. Các lần kết nối MQTT lỗi có thể làm vòng lặp chậm; không coi là thiết bị an ninh hoàn chỉnh. Cần xác nhận loại LCD và địa chỉ, flow Node-RED mới nhất (export JSON, bỏ token/mật khẩu) và ảnh dây nếu lỗi. Không cần cung cấp mật khẩu GitHub/WiFi cho ChatGPT.
