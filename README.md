# VEX V5 – Team 73314A – Competition code

Mã nguồn thi đấu (Competition template) của đội **73314A**, viết bằng VEXcode V5 C++.
*Competition code of VEX V5 team 73314A, written in VEXcode V5 C++.*

## Tệp / Files

| Tệp | Mô tả |
|---|---|
| `Competition.v5cpp` | Dự án VEXcode V5 dùng khi thi đấu: mở trực tiếp bằng VEXcode V5 (4.60 trở lên). *Competition project.* |
| `src/main.cpp` | Cùng mã nguồn Competition, dạng `.cpp` để đọc trên GitHub. *Same code as plain C++.* |
| `tests/Test_73314A.v5cpp` | Bản test để luyện tập không cần Field Control. *Practice/test project.* |
| `tests/test_main.cpp` | Mã nguồn của bản test, dạng `.cpp`. |

## Robot

- **Toggle** (phía sau / rear): khí nén (pneumatic), bật/tắt bằng một van.
- **Cascade lift** (giữa / middle): 2 motor nâng hạ, tính chiều cao theo inch (tối đa 45").
- **Claw** (phía trước / front): kẹp + motor xoay vị trí kẹp.
- Khung gầm 4 motor, chạy kiểu arcade. *4-motor arcade drivetrain.*

## Cổng / Ports

| Cổng | Thiết bị | Ghi chú |
|---|---|---|
| 11, 12 | `MotorGroupLeft` | Bánh trái (motor 12 đảo chiều) |
| 19, 20 | `MotorGroupRight` | Bánh phải (motor 19 đảo chiều) |
| 5, 6 | `MotorLift` | Cascade lift (motor 6 đảo chiều) |
| 8 | `MotorClaw` | Kẹp (đảo chiều) |
| 9 | `MotorClawPosition` | Xoay vị trí kẹp |
| 3-wire H | `DigitalOutToggle` | Van khí nén của toggle |

Tất cả motor dùng hộp số 18:1 (green). *All motors use 18:1 cartridges.*

## Điều khiển / Controls

| Nút | Chức năng |
|---|---|
| Axis 3 / Axis 1 | Tiến-lùi / rẽ (arcade, 90% tốc độ) |
| L1 / L2 | Nâng / hạ lift |
| R1 / R2 | Mở / đóng kẹp |
| B | Bật/tắt toggle khí nén |
| Y | Xoay kẹp 450° qua lại |

**Trước trận (pre-auton)**, chọn chương trình tự động trên tay cầm:

| Nút | Chọn |
|---|---|
| Up | Đội: RED ↔ BLUE |
| Left | Vị trí: LEFT ↔ RIGHT |
| Right | Chế độ: AUTO ↔ SKILLS |

**Bản test** có thêm: nút **A** chạy auto rồi chuyển sang lái tay, nút **X** vào thẳng lái tay, và dòng hiện độ lift trên tay cầm.

## Tự động / Autonomous

- `AutoMatch()`: chạy theo đội + vị trí đã chọn (`AutoLeft/RightRed/Blue`).
- `AutoSkill()`: bật toggle rồi chạy `AutoRight()`.
- Hàm hỗ trợ: `AutoDirection(inch)`, `AutoTurn(độ)`, `AutoLift(inch)`, `AutoClaw()`.

## Giấy phép / License

[MIT](LICENSE) – tự do sử dụng, sửa đổi và chia sẻ, chỉ cần giữ lại thông báo bản quyền.
