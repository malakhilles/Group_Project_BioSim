# BioSim OR：安裝與遊玩說明（終端機版）

[English](SETUP.md) | **繁體中文**

BioSim OR 是一款在終端機執行的手術模擬遊戲，支援英文與繁體中文。
你會隨機拿到一個病人案例，閱讀每個手術步驟，並一邊觀察病人的生命徵象，一邊選出正確的做法。

要試玩的話，需要從程式碼編譯遊戲（支援 Windows、Mac 與 Linux）。

---

## 安裝

### 步驟一：取得程式碼

從下面兩種方式選一種：

- **使用 Git：**
  ```
  git clone https://github.com/malakhilles/Group_Project_BioSim.git
  cd Group_Project_BioSim
  ```
- **不使用 Git：** 打開 https://github.com/malakhilles/Group_Project_BioSim ，點綠色的 **Code** 按鈕，再點 **Download ZIP**，下載後解壓縮。

如果網頁顯示「404」或「not found」，代表這個儲存庫是私人的。請找我們把你加入，或向我們索取程式碼的 ZIP 檔。

### 步驟二：編譯並執行

#### Windows（Visual Studio 編譯器）

1. 安裝 **Visual Studio Community**（免費）：https://visualstudio.microsoft.com/
   安裝時勾選 **「使用 C++ 的桌面開發」**（Desktop development with C++），只需要這一項。
2. 按 Windows 鍵，搜尋 **Developer PowerShell for VS** 並打開它。
   （一般的 PowerShell 不行，因為它找不到編譯器。）
3. 進入遊戲資料夾，例如：
   ```
   cd "C:\Users\你的名字\Downloads\Group_Project_BioSim"
   ```
4. 編譯遊戲（`mkdir build` 只有第一次需要）：
   ```
   mkdir build
   cl /nologo /utf-8 /std:c++17 /EHsc *.cpp /Fo:build\ /Fe:build\biosim.exe
   ```
   `/utf-8` 很重要：少了它，中文會變成亂碼。
5. 開始遊玩：
   ```
   .\build\biosim.exe
   ```

#### Mac

1. 打開 **終端機（Terminal）** 並安裝編譯器（只需要一次）：
   ```
   xcode-select --install
   ```
2. 進入遊戲資料夾，編譯並開始遊玩：
   ```
   cd ~/Downloads/Group_Project_BioSim
   mkdir -p build
   clang++ -std=c++17 *.cpp -o build/biosim
   ./build/biosim
   ```

#### Linux

```
cd Group_Project_BioSim
mkdir -p build
g++ -std=c++17 *.cpp -o build/biosim
./build/biosim
```

---

## 遊戲玩法

1. 在主選單輸入數字，然後按 **Enter**：

   | 按鍵 | 功能 |
   |---|---|
   | `1` | 開始隨機手術（疝氣修補或心導管 PCI） |
   | `2` | 打開醫學術語表 |
   | `3` | 離開 |

2. 閱讀病人簡報，然後按 **Enter**。
3. 每個手術步驟都會顯示生命徵象監視器、目前狀況和 3 個選項：

   | 按鍵 | 功能 |
   |---|---|
   | `1` `2` `3` | 選擇選項 |
   | `H` | 取得提示（每場手術 2 次） |
   | `G` | 打開術語表 |

4. 注意生命徵象（血壓、心率、血氧、失血量），失誤會讓它們變差。
   如果病人開始出血，你最多有 3 次機會止血。
5. 手術結束後會得到評分：**S**、**A**、**B** 或 **F**（失敗）。
   致命失誤、無法控制的大出血，或生命徵象達到危急程度，都會讓手術提早結束。

---

## 遇到問題？

| 問題 | 解決方法 |
|---|---|
| `'cl' is not recognized` | 你開的是一般的 PowerShell，請改開 **Developer PowerShell for VS**（見步驟二 Windows）。 |
| 中文顯示成 `???` 或奇怪符號 | Windows：編譯指令要加上 `/utf-8` 再重新編譯，也可以試著在 **Windows 終端機** 執行遊戲。 |
| 中文顯示成空白方框 | 終端機的字型沒有中文字，請改用 Windows 終端機，或更換終端機字型。 |
| `cannot open output file build\biosim.exe` | 缺少 `build` 資料夾，請先執行 `mkdir build`。 |
