# Mobile Hangar Lobby Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Sảnh Hangar mobile: 5 robot trên bệ 3D, UI ở mép, chạm robot để chọn/mở Chi tiết.

**Architecture:** `IDRobotVisuals` (hàm thuần dùng chung fit model/hardpoint) → `AIDHangarDisplay` (actor chỉ mesh, dựng bệ + robot từ `UIDProgression`) → `AIDController` spawn/hủy display, đặt camera tổng quan/zoom → `SIDFrontEnd` màn `Hangar` (sảnh) mới + `Detail` (nội dung Hangar cũ).

**Tech Stack:** UE 5.4.4 C++, Slate, Automation tests.

**Spec:** `docs/superpowers/specs/2026-12-09-mobile-hangar-lobby-design.md`

## Global Constraints
- Không shop/tiền tệ/thanh toán giả; không sao chép nhận diện War Robots.
- Không đổi luồng deploy/progression/catalog; test `IronDawn.FrontEnd.Deployment` hiện có phải tiếp tục pass.
- UI tiếng Việt. Không có git trong dự án → không commit.

## Review Focus
- Màn hình 4:3 (tablet): scale = min(H/720, W/1280) không tràn → kiểm tra bằng hàm `IDLobbyScale` test.
- Không có viewport (test/NullRHI): hotspot ẩn, không crash → test Deployment dựng widget sảnh.
- Loadout bay không hợp lệ/thiếu súng: display vẫn dựng robot, 0 súng → test display.
- Mở front-end rồi Ra trận: display và camera bị hủy → test Deployment.
- Đổi robot của bay trong Chi tiết: display cập nhật bay đó → test display `Rebuild`.

---

### Task 1: IDRobotVisuals dùng chung
**Files:** Create `Source/IronDawn/IDRobotVisuals.h/.cpp`; Modify `IDRobot.cpp` (`ApplyImportedAppearance`, `OnRep_Appearance` hardpoint offset); Test `IDHangarTests.cpp`.
**Produces:**
- `FTransform IDRobotVisuals::FitModel(const FBox& SourceBounds,int32 Frame,float FloorZ,float ExtraScale=1.f)` — xoay yaw -90, cao 260 (Frame 3: 330)×ExtraScale, tâm XY về 0, đáy tại FloorZ.
- `FVector IDRobotVisuals::HardpointOffset(int32 Index,int32 Count,int32 Frame)` — `(62,(I-(Count-1)*.5)*65, Frame==1?20:52)` so với tâm capsule.
- `constexpr float IDRobotVisuals::CapsuleHalfHeight=140.f`.
- [ ] Test `IronDawn.Hangar.Visuals`: FitModel(box (-50..50, -20..20, 0..100), 0, -140) → transformed bounds min Z ≈ -140, height ≈ 260; Frame 3 → 330; ExtraScale 1.5 → 390. HardpointOffset(0,2,0).Y == -32.5, (1,2,0).Y == 32.5.
- [ ] Build fail, implement, AIDRobot dùng lại hàm (hành vi giữ nguyên), test pass.

### Task 2: AIDHangarDisplay
**Files:** Create `IDHangarDisplay.h/.cpp`; Test `IDHangarTests.cpp`.
**Produces:** `AIDHangarDisplay : AActor` (không replicate, không collision)
- `void Build(UIDProgression* P)` dựng sàn/tường/5 bệ + robot từng bay; `void RebuildBay(UIDProgression*,int32 Bay)`; `void SetSelectedBay(int32)`.
- `FVector GetPadTop(int32 Bay) const`, `FVector GetRobotTop(int32 Bay) const`, `int32 GetDisplayedArchetype(int32) const`, `int32 GetDisplayedWeaponCount(int32) const`, `int32 GetSelectedBay() const`.
- `FTransform GetOverviewCamera() const`, `FTransform GetBayCamera(int32) const`, `static constexpr float CameraFov=50.f`, `static constexpr int32 BayCount=5`, robot ExtraScale 1.5.
- [ ] Test `IronDawn.Hangar.Display`: world test + progression save tạm; Build → 5 bay, archetype = `GetEquippedRobot`, weapon count = loadout combat build; EquipRobot(2,2)+RebuildBay → archetype 2; SetSelectedBay(3); phép chiếu thủ công (hFOV 50, 16:9) từ GetOverviewCamera: mọi PadTop và RobotTop có |x_ndc|<0.8, |y_ndc|<0.9.
- [ ] Implement, pass.

### Task 3: Controller + sảnh Slate
**Files:** Modify `IDController.h/.cpp`, `IDFrontEnd.h/.cpp`, `IDFrontEndTests.cpp`.
**Produces:** `AIDController::GetHangarDisplay()`, `FocusHangarBay(int32 Bay /*-1 = tổng quan*/)`, `bool ProjectHangarBay(int32 Bay,FVector2D& Pixel) const`; `EScreen::Detail`; `float IDLobbyScale(FVector2D Viewport)`.
- [ ] Mở rộng test Deployment: sau OpenFrontEnd có display 5 bay; camera ở overview; Navigate Detail → camera bay đã chọn; Escape/Navigate Hangar → overview; SelectBay(1) → display selected 1; deploy → display bị hủy. Test `IDLobbyScale((1280,720))==1`, `((2340,1080))==1.5`, `((1024,768))==0.8`.
- [ ] Implement sảnh: thanh trên, cột icon trái, RA TRẬN + chế độ phải, nhãn/hotspot bệ, banner, nút Chi tiết; Detail = panel cũ + nút "‹ Sảnh".
- [ ] `Scripts/build.sh` + `Scripts/test.sh` pass; cập nhật README mục Giao diện mở game.
