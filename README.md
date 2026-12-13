# pwp-MeArm-4Axis

[![完整專題報告](https://img.shields.io/badge/📄_專題報告-final--mearm--project.md-blue?style=for-the-badge)](final-mearm-project.md) [![License: MIT](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](LICENSE)
![Arduino](https://img.shields.io/badge/Arduino-UNO_R3-00979D?style=flat-square&logo=arduino&logoColor=white) ![3D Printing](https://img.shields.io/badge/3D_Print-PLA-orange?style=flat-square)

一個 MeArm 四軸機械手臂的製作流程紀錄 GitHub 倉庫

## 完整專題報告

---> **[閱讀完整專題報告（final-mearm-project.md）](final-mearm-project.md)**  
>包含專題動機與目標、四連桿機構與元件規格、機構/電路/程式實作、測試問題排除與檢討展望。

## 專案簡介
本專案為高三工程專題，透過工程設計流程 (EDP) 開發一台結合 Arduino 控制與數位製造的 MeArm 四軸機械手臂。

## 開發計畫＆目前進度
- [x] 專案建立與主題確定
- [x] 零件繪製與 3D 列印
- [x] 搖桿控制測試
- [x] Arduino 電路模擬搭設
- [x] 組裝及測試各部件運作情形
- [x] 編寫完整動作程式碼
- [x] 系統測試與工程迭代（專題報告進度）
- [ ] 優化步進邏輯使操縱更順暢
- [ ] 新增預設運動夾取動作
- [ ] 新增特殊互動功能

## 成果照片

### 3D 列印部件
<img src = "images/parts/20261006_090924.jpg" alt="PartsUp" width="400" />

---

### 組裝成品
<img src="images/operation/20261124_094605.jpg" width="500">

---

### 夾取測試
<img src="images/operation/20261124_094511.jpg" width="400">


## 開發團隊與分工
| 職責分工 | 工作內容 | 負責人 |
| --- | --- | --- |
| 專案經理 (PM) | 負責專案時程控管、GitHub Repository 維護與 README 撰寫 | pwp-LeoHou_Monkey (12) |
| 機構工程師 | 負責 Onshape CAD 建模、機構干涉檢查、雷切與 3D 列印製作 | 5, 9 |
| 電路與韌體工程師 | 負責 Arduino 電路接線、麵包板搭設與搖桿/伺服馬達驅動程式撰寫 | 5, 9 |
| AI 與控制邏輯工程師 | 負責 AI Prompt 提問紀錄、控制邏輯優化與故障診斷分析 |  |
