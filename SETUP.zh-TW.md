# BioSim OR：安裝與遊玩說明

[English](SETUP.md) | **繁體中文**

BioSim OR 是一款在終端機執行的手術模擬遊戲，支援英文與繁體中文。
你會隨機拿到一個病人案例，閱讀每個手術步驟，並一邊觀察病人的生命徵象，一邊選出正確的做法。

遊戲有兩個版本：

- **終端機版：** 從程式碼編譯遊戲（支援 Windows、Mac 與 Linux），見 [安裝](#安裝)。
- **網頁版：** 用瀏覽器打開一個檔案就能玩，不用安裝，見 [網頁版](#網頁版)。

**只想玩遊戲？** 取得單一檔案 **`BioSimOR.html`**（在 `web/dist/` 裡，或向我們索取），雙擊就能玩，不需要程式碼，也不需要網路。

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

## 網頁版

同一款遊戲也可以在瀏覽器中遊玩，畫面是像素風的手術室，不需要安裝任何東西。

### 開始遊玩

1. 取得程式碼（見上方步驟一）。
2. 打開 `web` 資料夾，雙擊 **`index.html`**，就會用瀏覽器開啟（Chrome、Edge、Firefox 或 Safari 都可以）。
3. 在右上角選擇 **English** 或 **中文**，遊戲會記住你的選擇。

第一次開啟時請保持連網：像素字型來自 Google Fonts。沒有網路也能玩，只是會換成一般字型。

### 操作方式

| 按鍵或點擊 | 功能 |
|---|---|
| 主選單按 `1` | 開始隨機手術（疝氣修補或心導管 PCI） |
| 主選單按 `2` | 打開術語表 |
| `A` `B` `C` 或 `1` `2` `3` | 選擇選項 |
| `↑` `↓` 再按 `Enter` | 在選項之間移動並選擇 |
| 把游標移到選項上 | 螢幕上對應的位置會亮起來（反過來也可以） |
| 點螢幕上的標記 | 選擇那個選項 |
| `H` | 取得提示，會顯示在螢幕下方（每場手術 2 次） |
| `G` | 打開術語表 |
| `Enter` | 看完梅醫師的回覆後繼續 |
| `Esc` 或房子按鈕 | 離開手術：重新開始此病例、回主選單，或繼續手術 |

規則、生命徵象和評分都和終端機版完全一樣。

### 打包成單一檔案分享

**`web/dist/BioSimOR.html`** 是整個網頁版遊戲的單一檔案：遊戲引擎、圖片和字型全都包在裡面。只要把這個檔案傳給朋友（用聊天軟體、電子郵件或隨身碟），對方雙擊就能玩，不需要程式碼、不用安裝，也不需要網路。

如果你修改了 `web/` 裡的任何東西（或重新編譯了 `biosim.js`），請重新打包，讓檔案包含你的修改：

1. 安裝 **Python 3**，然後執行一次：`pip install fonttools pillow`
2. 在專案資料夾執行：`python web/pack.py`
3. 新的檔案會在 `web/dist/BioSimOR.html`。

第一次執行需要網路：它會把兩種字型下載到 `web/.fontcache/`（Git 會略過這個資料夾），之後就會直接使用已下載的字型。

### 修改 C++ 程式碼後重新編譯（開發者才需要）

`web/biosim.js` 是編譯給瀏覽器用的 C++ 遊戲引擎，單純遊玩不需要任何工具。如果你修改了引擎檔案（`surgery`、`surgeryStep`、`patient`、`vitalSigns`）或 `web/bridge.cpp`，就要重新編譯：

1. 安裝 **Emscripten**：https://emscripten.org/docs/getting_started/downloads.html
2. 編譯：
   - **Windows：** 打開 **Emscripten Command Prompt**（`emsdk\emcmdprompt.bat`），再執行 `web\build.bat`。
   - **Mac / Linux / Git Bash：** 依照 Emscripten 網頁的說明執行 `emsdk_env`，再執行 `sh web/build.sh`。
3. 在瀏覽器重新整理 `index.html`。
4. 執行 `python web/pack.py`，同時更新單一檔案（見打包成單一檔案分享）。

---

## 遇到問題？

| 問題 | 解決方法 |
|---|---|
| `'cl' is not recognized` | 你開的是一般的 PowerShell，請改開 **Developer PowerShell for VS**（見步驟二 Windows）。 |
| 中文顯示成 `???` 或奇怪符號 | Windows：編譯指令要加上 `/utf-8` 再重新編譯，也可以試著在 **Windows 終端機** 執行遊戲。 |
| 中文顯示成空白方框 | 終端機的字型沒有中文字，請改用 Windows 終端機，或更換終端機字型。 |
| `cannot open output file build\biosim.exe` | 缺少 `build` 資料夾，請先執行 `mkdir build`。 |
| 網頁版：一直停在「手術室準備中…」或顯示「無法載入遊戲引擎」 | 缺少 `web/biosim.js`。請重新下載程式碼，或重新編譯（見網頁版）。 |
| 網頁版：字看起來不是像素風 | `index.html` 的字型是從網路載入的。請連上網路後重新整理頁面，或改玩 `web/dist/BioSimOR.html`，它已經內含字型。 |
| 網頁版：單一檔案玩起來是舊版本 | 它是在你修改之前打包的，請重新執行 `python web/pack.py`。 |
