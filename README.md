# VEX V5 – Team 73314A – Competition code

Mã nguồn thi đấu (Competition template) của đội **73314A**, viết bằng VEXcode V5 C++.
*Competition code of VEX V5 team 73314A, written in VEXcode V5 C++.*

## Tệp / Files

| Tệp | Mô tả |
|---|---|
| `Competition.v5cpp` | Dự án VEXcode V5 gốc: mở trực tiếp bằng VEXcode V5 (4.60 trở lên). *Original VEXcode V5 project.* |
| `src/main.cpp` | Cùng mã nguồn, tách ra dạng `.cpp` để đọc trên GitHub. *Same code as plain C++ for reading.* |

## Robot

- **Toggle** (phía sau / rear): xoay để chọn màu đội (xanh 90°, đỏ 180°).
- **Cascade lift** (giữa / middle): 2 motor nâng hạ.
- **Claw** (phía trước / front): kẹp + motor xoay vị trí kẹp.
- Khung gầm 4 motor, chạy kiểu arcade. *4-motor arcade drivetrain.*

## Cổng motor / Motor ports

| Cổng | Thiết bị | Ghi chú |
|---|---|---|
| 1, 2 | `MotorGroupLeft` | Bánh trái (motor 2 đảo chiều) |
| 3, 4 | `MotorGroupRight` | Bánh phải (motor 3 đảo chiều) |
| 5, 6 | `MotorLift` | Cascade lift (motor 6 đảo chiều) |
| 7 | `MotorToggle` | Toggle |
| 8 | `MotorClaw` | Kẹp |
| 9 | `MotorClawPosition` | Xoay vị trí kẹp |

Tất cả dùng hộp số 18:1 (green). *All motors use 18:1 cartridges.*

## Điều khiển / Controls

| Nút | Chức năng |
|---|---|
| Axis 3 / Axis 1 | Tiến-lùi / rẽ (arcade, 50% tốc độ) |
| L1 / L2 | Nâng / hạ lift |
| R1 / R2 | Mở / đóng kẹp |
| B | Bật/tắt toggle quay liên tục |
| Y | Xoay kẹp 450° qua lại |

**Trước trận (pre-auton)**, chọn chương trình tự động trên tay cầm:

| Nút | Chọn |
|---|---|
| Up | Đội: RED ↔ BLUE |
| Left | Vị trí: LEFT ↔ RIGHT |
| Right | Chế độ: AUTO ↔ SKILLS |

## Tự động / Autonomous

- `AutoMatch()`: chạy theo đội + vị trí đã chọn (`AutoLeft/RightRed/Blue`).
- `AutoSkill()`: chỉnh toggle theo màu đội rồi chạy `AutoRight()`.
- Hàm hỗ trợ: `AutoDirection(inch)`, `AutoTurn(độ)`, `AutoLift(chiều cao)`, `AutoClaw()`.

## Giấy phép / License

[MIT](LICENSE) – tự do sử dụng, sửa đổi và chia sẻ, chỉ cần giữ lại thông báo bản quyền.
