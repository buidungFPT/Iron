e21958c5969dbc438e7c3083e2cee55c9bf5bf6b76cca2f079a9f5463187b3e6  Source/IronDawn/IDUIIcons.h
4cbdd2c388f4c5e4b32e566c02b840b2d70f7f5ed246fff0116b92d7fea69643  Source/IronDawn/IDUIIcons.cpp
6d3dec3a0634faabbfa1125ec05b671bd8e86cffa892ae3b6210212534827179  Source/IronDawn/IDUIButton.h
929807630f77cc54ccf1587179ac48add921d5353b137d078638c1496b0eb41b  Source/IronDawn/IDUIButton.cpp
88239fab628b837c739ea5a96a711f56c953c2c58ae3aa263b697a6512b6b471  Source/IronDawn/IDLobbyPanels.h
2133698baa78e4e1504ade4d12865e2d125edcd9e1360f627d7e64a4df4b36ed  Source/IronDawn/IDLobbyPanels.cpp
980666ee527f0d146d9b3980488c6cdac3260d1029d6c09b4d601407b123e6bc  Source/IronDawn/IDLobbyPanelsTests.cpp

Đã sửa:
- SIDUIButton đặt pivot giữa khi nhấn; SIDUIReveal có opacity/scale nội suy theo Duration.
- Badge Chiến dịch đếm milestone chiến dịch đủ điều kiện, tách khỏi nhiệm vụ ngày.
- Giữ null-safe cho GI/subsystem và không build Unreal theo yêu cầu.

Chưa làm/giới hạn:
- SIDXPProgressRing hiện chỉ nhận float/int theo API có sẵn trong IDUIProfile.h (ngoài phạm vi file), nên chưa thể truyền TAttribute lambda mà không sửa file ngoài phạm vi.
- Chưa chạy build/test Unreal theo yêu cầu.

Danh sách file trong phạm vi T1:
- Source/IronDawn/IDUIIcons.h
- Source/IronDawn/IDUIIcons.cpp
- Source/IronDawn/IDUIButton.h
- Source/IronDawn/IDUIButton.cpp
- Source/IronDawn/IDLobbyPanels.h
- Source/IronDawn/IDLobbyPanels.cpp
- Source/IronDawn/IDLobbyPanelsTests.cpp
- docs/work/wr-ui-parity-20261209/T1/api.md
- docs/work/wr-ui-parity-20261209/T1/result.md
