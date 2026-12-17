// surgeryStep.h
// The QUESTION BOOK of the game.
// It describes each surgery step: the question, the 3 choices, and what each
// choice does to the patient. It only stores data. It does not print, read
// input or apply any rules (surgery.cpp does that).

#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include "vitalSigns.h"   // VitalDelta: 記錄 BP, HR, SpO2 與失血量的變化

// 選項的嚴重程度（正確、輕微失誤、中度失誤、致命失誤）
enum Severity { CORRECT, MINOR, MODERATE, FATAL };

// 單一選項的資料結構（struct 成員預設為 public）
struct Option {
    std::string text;              // 玩家看到的選項文字（中英雙語）
    Severity severity = CORRECT;   // 選項嚴重程度
    VitalDelta delta;              // 對病人生命徵象的影響 {BP, HR, SpO2, 失血mL}
    std::string complication;      // 記錄在報告中的併發症（空字串代表無）
    std::string feedback;          // 選完後顯示的回饋訊息（中英雙語）
    bool retry = false;            // true = 留在這一步重選；false = 進入下一步
};

// 病例資料：病人基本資料、術前簡報與術後報告內容（surgery.cpp 會用到）
struct CaseInfo {
    std::string title;                    // 手術名稱（中英雙語）
    std::string name;                     // 病人姓名
    std::string complaint;                // 主訴與診斷（中英雙語）
    int age = 0;                          // 病人年齡
    std::vector<std::string> tips;        // 術前的 3 個提示
    std::vector<std::string> stepMap;     // 5 個步驟的流程圖
    std::vector<std::string> takeaways;   // 術後報告的學習重點
};

// 代表「手術中的一個步驟」：包含題目、提示與 3 個選項
class SurgeryStep {
public:
    // 每個步驟固定有 3 個選項
    static const int NUM_OPTIONS = 3;

    // 預設建構子
    SurgeryStep();

    // 帶參數建構子
    SurgeryStep(const std::string& id, const std::string& title,
                const std::string& scenario, const std::string& ascii,
                const std::string& hint,
                const Option& option1, const Option& option2, const Option& option3);

    // 解構子
    ~SurgeryStep();

    // 只讀 Getter（不修改物件狀態）
    const std::string& getId() const;
    const std::string& getTitle() const;
    const std::string& getScenario() const;
    const std::string& getAscii() const;
    const std::string& getHint() const;
    const Option& getOption(int index) const;   // index 0..2，超出範圍會丟出 std::out_of_range

    // 回傳指向「正確選項」的常數指標（找不到回傳 nullptr）
    const Option* findCorrectOption() const;

    // 取得總共建立過幾個步驟物件
    static int getTotalStepsCreated();

    // 運算子多載
    const Option& operator[](int index) const;              // 用 step[0] 取得選項
    bool operator==(const SurgeryStep& other) const;        // 比較兩個步驟 ID 是否相同
    friend std::ostream& operator<<(std::ostream& out, const SurgeryStep& step); // 用 cout << step 印出題目

private:
    std::string id;                // 例如 "H1" 或 "P3"
    std::string title;             // 步驟標題
    std::string scenario;          // 情境問題（中英雙語）
    std::string ascii;             // ASCII 圖示（若有）
    std::string hint;              // 提示文字（中英雙語）
    Option options[NUM_OPTIONS];   // 存放 3 個選項的陣列

    // 所有 SurgeryStep 物件共用的計數器
    static int totalStepsCreated;
};

// ----- 輔助與驗證函式 -----
// 將 Severity 轉成中英文說明字串
std::string severityToString(Severity severity);

// 檢查每個步驟是否都「剛好只有一個」CORRECT 選項
bool validateSteps(const std::vector<SurgeryStep>& steps);

// ----- 遊戲題庫與輔助資料函式 -----
std::vector<SurgeryStep> buildHerniaSteps();
std::vector<SurgeryStep> buildPCISteps();
CaseInfo herniaCase();   // 病例一的病人資料與簡報內容
CaseInfo pciCase();      // 病例二的病人資料與簡報內容
const std::vector<std::string>& hemostasisOptions();
const std::vector<std::pair<std::string, std::string>>& glossary();
