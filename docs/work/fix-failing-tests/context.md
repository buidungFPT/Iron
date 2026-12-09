# Sửa 3 automation test đang fail — tài liệu bàn giao (2026-12-09)

## Mục tiêu
Cho 3 test sau chạy đạt mà không làm hỏng các test khác:
- `IronDawn.Demo.CombatPresentation` ([IDDemoTests.cpp](../../../Source/IronDawn/IDDemoTests.cpp))
- `IronDawn.FrontEnd.Deployment` ([IDFrontEndTests.cpp](../../../Source/IronDawn/IDFrontEndTests.cpp))
- `IronDawn.Match.DeploymentLedger` ([IDMatchTests.cpp](../../../Source/IronDawn/IDMatchTests.cpp))

Cả 3 đã fail từ trước, trước đợt sửa HUD (xem `Saved/TestReports/index.json` lúc 15:58: 65 đạt / 3 fail). Hiện tại: 76 đạt / 3 fail.

## Các assertion đang fail (lần chạy gần nhất)
**IronDawn.Demo.CombatPresentation**
- IDDemoTests.cpp:33 `Actual firing creates a shipping-visible muzzle effect` (mong đợi true)
- IDDemoTests.cpp:35 `Standalone impact spawns` (mong đợi khác null)
- IDDemoTests.cpp:67 `Effects can spawn again after previous visuals are destroyed`
- IDDemoTests.cpp:70 `Direct shield impact spawns` (mong đợi khác null)

**IronDawn.FrontEnd.Deployment**
- :72 `Showroom removed on deployment` (mong đợi null)
- :118 `Deployment succeeds with valid profile`; :119 `Deployment closes frontend`
- :121 `Showroom actor destroyed`; :122 `Match resumes on deployment`; :123 `Combat cursor hidden` / `Combat camera restored`
- :128 `Robot upgrade snapshot applied` (mong đợi 1890, thực tế 1800); :129 `Upgrade changes combat hull`; :130 `Selected mode starts`
- :136 `Robot input restored`; :139 `Startup menu cannot reset a live match`; :141 `Deployed build cannot change via legacy equip` (mong đợi 60, thực tế 61); :151 `Human selects next saved build`
- Log có dòng: `Failed to read file Saved/SaveGames/IronDawnFrontendTest_*.sav`. Có thể nguyên nhân gốc là deploy đầu tiên (:118) fail, các assertion sau chỉ là hệ quả.

**IronDawn.Match.DeploymentLedger**
- IDMatchTests.cpp:40 `Bot activates real ability API` (mong đợi true)

## Ràng buộc
- Đọc `/home/hiepcao/AGENTS.md` (quy tắc chung). Không `git commit`/push (dự án cũng không phải git repo).
- Tìm nguyên nhân gốc trước. Ưu tiên sửa code game. Chỉ sửa test khi chứng minh được test sai so với hành vi đã thiết kế; mọi lần sửa test phải ghi rõ lý do vào file kết quả.
- Không hoàn tác thay đổi gần đây của người khác. Những file vừa được sửa và chỉ được đụng vào nếu thật sự cần:
  - `IDHUD.cpp/.h`, `IDHUDTests.cpp`: HUD mobile mới, font Canvas, ảnh thẻ robot.
  - `IDFrontEnd.cpp:101`: đổi HAWK → RONIN.
  - `IDRobot.cpp`, `IDHangarDisplay.cpp`, `IDRoninAnimInstance.*`: model RONIN.
- Bối cảnh từ đợt trước (`docs/work/ronin-scout/progress.md`): có nhiều sửa lỗi biên dịch tối thiểu trong `IDShop` (save fields), `IDBotController` (đường tìm đường thoát kẹt của bot), `IDController`. Đây là những nghi phạm đáng xem trước cho lỗi deploy/shop/bot.
- Unreal Editor có thể đang mở. Build và test bằng dòng lệnh vẫn chạy được, nhưng editor phải mở lại mới dùng code mới.

## Cách kiểm chứng
```bash
cd /home/hiepcao/IronDawn
Scripts/build.sh > /tmp/irondawn-build.log 2>&1; echo $?
# chạy từng test (đổi tên test cần chạy):
/home/hiepcao/Applications/Unreal_Engine_5.4.4/Engine/Binaries/Linux/UnrealEditor-Cmd "$PWD/IronDawn.uproject" -unattended -NullRHI -nosound -nop4 -useeventloop=false -ddc=IronDawnLocalDDC -NoZenAutoLaunch '-ExecCmds=Automation RunTests IronDawn.FrontEnd.Deployment,Automation Quit' > /tmp/irondawn-test.log 2>&1
grep -E "Test Completed|Error:" /tmp/irondawn-test.log
# cuối cùng chạy toàn bộ: thay tên test bằng "IronDawn"; yêu cầu 79/79 đạt (hoặc giải thích rõ test nào còn fail)
```

## Kết quả phải ghi
`docs/work/fix-failing-tests/result.md`, gồm:
- nguyên nhân gốc của từng test;
- file và hàm đã sửa;
- test nào bị sửa và vì sao;
- lệnh đã chạy và kết quả (số test đạt/fail);
- vấn đề còn lại.
