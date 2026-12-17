// surgeryStep.cpp
// The QUESTION BOOK of the game: every step, every choice and its effect.
// Numbers are written as VitalDelta { BP, HR, SpO2, blood loss in mL }.
// Example: {-15, 0, 0, 250} means BP drops by 15 and the patient loses 250 mL of blood.
// 遊戲題庫與類別的「實作檔」（Implementation）

#include "surgeryStep.h"
#include <stdexcept>

using namespace std;

// 初始化 static 資料成員
int SurgeryStep::totalStepsCreated = 0;

// =====================================================================
// SurgeryStep 類別實作
// =====================================================================

// 預設建構子
SurgeryStep::SurgeryStep()
    : id(""), title(""), scenario(""), ascii(""), hint("") {
    ++totalStepsCreated;
}

// 帶參數建構子（使用成員初始化列表）
SurgeryStep::SurgeryStep(const string& id, const string& title,
                         const string& scenario, const string& ascii,
                         const string& hint,
                         const Option& option1, const Option& option2, const Option& option3)
    : id(id), title(title), scenario(scenario), ascii(ascii), hint(hint) {
    this->options[0] = option1;
    this->options[1] = option2;
    this->options[2] = option3;
    ++totalStepsCreated;
}

// 解構子
SurgeryStep::~SurgeryStep() {
    // 無動態配置記憶體
}

// Getters
const string& SurgeryStep::getId() const       { return id; }
const string& SurgeryStep::getTitle() const    { return title; }
const string& SurgeryStep::getScenario() const { return scenario; }
const string& SurgeryStep::getAscii() const    { return ascii; }
const string& SurgeryStep::getHint() const     { return hint; }

// 取得第 index 個選項
const Option& SurgeryStep::getOption(int index) const {
    if (index < 0 || index >= NUM_OPTIONS) {
        throw out_of_range("Choice must be 1, 2 or 3");
    }
    return options[index];
}

// 使用指標掃描 options 陣列，找出正確選項
const Option* SurgeryStep::findCorrectOption() const {
    const Option* ptr = this->options;   // 指向陣列第 0 格
    const Option* found = nullptr;

    for (int i = 0; i < NUM_OPTIONS; ++i) {
        if ((ptr + i)->severity == CORRECT) {
            found = (ptr + i);
            break;   // 找到正確選項就立刻跳出迴圈
        }
    }
    return found;
}

// 回傳已建立的步驟總數
int SurgeryStep::getTotalStepsCreated() {
    return totalStepsCreated;
}

// 運算子多載 []：等同於 step.getOption(index)
const Option& SurgeryStep::operator[](int index) const {
    return this->getOption(index);
}

// 運算子多載 ==：透過步驟 ID 判斷兩個 SurgeryStep 是否相同
bool SurgeryStep::operator==(const SurgeryStep& other) const {
    return this->id == other.id;
}

// 運算子多載 <<：可直接用 cout << step 印出題目與選項
ostream& operator<<(ostream& out, const SurgeryStep& step) {
    out << "\n[" << step.id << "] " << step.title << "\n";
    out << step.scenario << "\n";
    for (int i = 0; i < SurgeryStep::NUM_OPTIONS; ++i) {
        out << (i + 1) << ") " << step.options[i].text << "\n";
    }
    return out;
}

// =====================================================================
// 輔助與驗證
// =====================================================================

// 將 Severity 轉成中英文
string severityToString(Severity severity) {
    switch (severity) {
        case CORRECT:
            return "CORRECT (正確)";
        case MINOR:
            return "MINOR (輕微失誤)";
        case MODERATE:
            return "MODERATE (中度失誤)";
        case FATAL:
            return "FATAL (致命失誤)";
        default:
            return "UNKNOWN (未知)";
    }
}

// 計算單一步驟內有幾個 CORRECT 選項，並透過參考參數回傳結果
static void countCorrectInStep(const SurgeryStep& step, int& correctCount) {
    correctCount = 0;
    for (int i = 0; i < SurgeryStep::NUM_OPTIONS; ++i) {
        if (step[i].severity != CORRECT) {
            continue;   // 不是正確選項就跳過
        }
        ++correctCount;
    }
}

// 遞迴檢查每個步驟是否剛好只有一個正確選項
static bool validateStepsRecursive(const vector<SurgeryStep>& steps, int index) {
    if (index >= static_cast<int>(steps.size())) {
        return true;
    }

    int correctCount = 0;
    countCorrectInStep(steps[index], correctCount);

    return (correctCount == 1) && validateStepsRecursive(steps, index + 1);
}

// 驗證
bool validateSteps(const vector<SurgeryStep>& steps) {
    return validateStepsRecursive(steps, 0);
}

// 建立單一選項的輔助函式
static Option makeOption(const string& text, Severity severity, VitalDelta delta,
                         const string& complication, const string& feedback,
                         bool retry) {
    Option opt;
    opt.text = text;
    opt.severity = severity;
    opt.delta = delta;
    opt.complication = complication;
    opt.feedback = feedback;
    opt.retry = retry;
    return opt;
}

// =====================================================================
// 病例一：INGUINAL HERNIA (步驟 H1 ~ H5)
// =====================================================================

vector<SurgeryStep> buildHerniaSteps() {
    vector<SurgeryStep> steps;

    // ----- H1: 皮膚切開 -----
    Option h1Opt1 = makeOption(
        "Parallel to the inguinal ligament\n   平行於腹股溝韌帶",
        CORRECT, {0, 0, 0, 0}, "",
        "Good job! Clean incision with minimal bleeding.\n很棒！切口乾淨，幾乎沒出血。",
        false);
    Option h1Opt2 = makeOption(
        "Deep vertical cut toward the femoral region\n   朝股部方向深層垂直切開",
        MODERATE, {-15, 0, 0, 250}, "Femoral-region bleeding",
        "Watch out! You nicked a vessel! Blood loss increases!\n小心！傷到血管了！病人開始大量失血！",
        true);
    Option h1Opt3 = makeOption(
        "Small transverse cut near the midline\n   靠近中線橫向切開",
        MINOR, {-10, 0, 0, 150}, "",
        "Poor exposure, minor bleeding occurred.\n手術視野不足，有輕微出血。",
        true);

    SurgeryStep stepH1(
        "H1",
        "Skin Incision (皮膚切開)",
        "Where do you make the incision?\n步驟一：你要從哪裡下刀？",
        "",
        "Follow the line of the inguinal ligament and stay away from the femoral region.\n提示：順著腹股溝韌帶走向切開，遠離股部血管區。",
        h1Opt1, h1Opt2, h1Opt3);
    steps.push_back(stepH1);

    // ----- H2: 外斜肌腱膜與神經保護 -----
    Option h2Opt1 = makeOption(
        "Cut the thin nerve directly to clear the view\n   直接切斷細神經讓視野更清楚",
        MODERATE, {0, 15, 0, 0}, "Ilioinguinal nerve injury",
        "Error! You cut the ilioinguinal nerve! Heart rate rises from pain.\n你切斷了髂腹股溝神經！心率因疼痛而上升。",
        false);
    Option h2Opt2 = makeOption(
        "Gently protect the nerve and incise the aponeurosis along its fibers\n   小心保護神經，順著肌纖維方向切開腱膜",
        CORRECT, {0, 0, 0, 0}, "",
        "Good job! Nerve protected and inguinal canal safely opened.\n很棒喔！神經沒受傷，腹股溝管安全打開了。",
        false);
    Option h2Opt3 = makeOption(
        "Forcefully push the bulge back without incising\n   不切開腱膜，直接把突出物強行塞回去",
        MINOR, {-10, 20, 0, 0}, "",
        "Error! Forceful reduction risks internal injury.\n錯誤！強行塞回去可能會造成內傷...",
        true);

    SurgeryStep stepH2(
        "H2",
        "External Oblique Aponeurosis (外斜肌腱膜)",
        "You see the tough white external oblique aponeurosis with a thin nerve on it. How do you proceed?\n步驟二：你看到白色的外斜肌腱膜上有一條細神經，接下來要怎麼處理？",
        "",
        "The thin nerve matters. Protect it and cut along the fibers.\n提示：這條細神經很重要，務必保護它並順著纖維方向切開。",
        h2Opt1, h2Opt2, h2Opt3);
    steps.push_back(stepH2);

    // ----- H3: 精索與疝囊 -----
    Option h3Opt1 = makeOption(
        "Cut the entire spermatic cord to easily remove the hernia sac\n   把整條精索切斷，以便移開疝氣囊",
        FATAL, {0, 25, 0, 0}, "Vas deferens & testicular artery transection",
        "FATAL ERROR! Vas deferens and testicular artery transected!\n歐不！輸精管和睪丸動脈被切斷！手術失敗！",
        false);
    Option h3Opt2 = makeOption(
        "Carefully separate the hernia sac from the spermatic cord\n   小心分離疝囊和精索",
        CORRECT, {0, 0, 0, 30}, "",
        "Good job! Hernia sac cleanly separated (+30 mL blood loss).\n很棒！疝囊被乾淨地分離了（失血 +30 mL）。",
        false);
    Option h3Opt3 = makeOption(
        "Puncture the bulging sac directly with scissors\n   直接用剪刀刺破突出的疝囊",
        MODERATE, {-25, 0, 0, 300}, "Small bowel laceration",
        "Watch out! You lacerated small bowel inside the sac! Blood loss increases!\n小心！你刺破了疝氣囊內的小腸！失血增加！",
        false);

    SurgeryStep stepH3(
        "H3",
        "Spermatic Cord and Hernia Sac (精索與疝囊)",
        "Inside the canal, you see the spermatic cord and the hernia sac. What is your next move?\n步驟三：在管腔內，你看到精索和疝囊。接下來要怎麼辦？",
        "",
        "The cord carries the vas deferens and testicular artery. Separate, do not cut.\n提示：精索內含輸精管與睪丸動脈，只能分離、絕不能切斷。",
        h3Opt1, h3Opt2, h3Opt3);
    steps.push_back(stepH3);

    // ----- H4: 處理疝囊內的小腸 -----
    Option h4Opt1 = makeOption(
        "Gently return the healthy intestine to the abdomen and close the sac\n   小心地把小腸放回腹腔，然後縫合疝囊",
        CORRECT, {0, 0, 0, 0}, "",
        "Good job! Healthy bowel safely returned and hernia sac closed.\n很棒！小腸安全地放回腹腔，疝囊也縫合了。",
        false);
    Option h4Opt2 = makeOption(
        "Cut out (resect) the exposed segment of small intestine\n   把凸出來的小腸切掉",
        FATAL, {0, 0, 0, 0}, "Unnecessary bowel resection",
        "FATAL ERROR! Unnecessary resection of healthy bowel!\n歐不！把健康的小腸切掉了！手術失敗！",
        false);
    Option h4Opt3 = makeOption(
        "Leave the intestine inside the canal and stitch the skin closed\n   把小腸留在管腔內，直接縫合皮膚",
        MINOR, {0, 20, 0, 0}, "",
        "Error! Leaving bowel trapped in the canal risks strangulation.\n錯誤！把小腸留在管腔內可能會嵌頓壞死。",
        true);

    SurgeryStep stepH4(
        "H4",
        "Managing the Bowel (腸道復位處理)",
        "Opening the sac reveals healthy pink small intestine. How do you manage it?\n步驟四：打開疝囊後，看到健康粉紅色的小腸。要怎麼處理？",
        "",
        "Pink, healthy bowel can be saved.\n提示：粉紅色代表血液循環良好、是健康的腸道，可以保留。",
        h4Opt1, h4Opt2, h4Opt3);
    steps.push_back(stepH4);

    // ----- H5: 人工網膜修補 -----
    Option h5Opt1 = makeOption(
        "Stitch deeply beneath the inguinal ligament for maximum hold\n   在腹股溝韌帶下方深層縫合",
        FATAL, {-70, 0, 0, 1200}, "Femoral vessel puncture",
        "FATAL ERROR! Needle punctured the deep femoral vessels! Massive bleeding!\n不！針頭刺破了深層股血管！大量出血！手術失敗！",
        false);
    Option h5Opt2 = makeOption(
        "Perform superficial tension-free sutures along the ligament edge\n   在韌帶邊緣進行淺層無張力縫合",
        CORRECT, {0, 0, 0, 20}, "",
        "Good job! Mesh secured safely (+20 mL blood loss).\n棒！人工網膜安全固定了（失血 +20 mL）。",
        false);
    Option h5Opt3 = makeOption(
        "Suture the mesh tightly around the spermatic cord with zero gap\n   在精索周圍緊密縫合網膜不留空隙",
        MODERATE, {0, 20, 0, 0}, "Spermatic cord strangulation/ischemia",
        "Error! Mesh is too tight and chokes the spermatic cord blood flow.\n錯！網膜縫太緊會壓迫精索的血液供應。",
        false);

    SurgeryStep stepH5(
        "H5",
        "Mesh Repair (人工網膜修補)",
        "You place a mesh to reinforce the abdominal wall. How do you suture it?\n步驟五：你放置了一片人工網膜來加強腹壁。要怎麼縫合？",
        "",
        "Stay superficial. The femoral vessels lie deep below the ligament.\n提示：保持淺層縫合，韌帶深處就是重要的股動脈與股靜脈。",
        h5Opt1, h5Opt2, h5Opt3);
    steps.push_back(stepH5);

    return steps;
}

// 病例一的病人資料、術前提示、步驟流程與學習重點
CaseInfo herniaCase() {
    CaseInfo info;
    info.title = "Inguinal Hernia Repair (腹股溝疝氣修補術)";
    info.name = "Mr. Lin (林先生)";
    info.age = 55;
    info.complaint = "Long history of heavy lifting. A bulge in the right groin gets bigger when coughing or standing and can be pushed back in. Diagnosis: inguinal hernia.\n長期搬重物。右側腹股溝有腫塊，咳嗽或站立時變大，可以推回去。診斷：腹股溝疝氣。";
    info.tips = {
        "The inguinal ligament runs from the hip bone (ASIS) to the pubic tubercle. The femoral vessels lie just below it.\n腹股溝韌帶從髂前上棘（ASIS）延伸到恥骨結節，股血管就在它的正下方。",
        "Protect the ilioinguinal nerve and the spermatic cord.\n保護髂腹股溝神經和精索。",
        "Healthy pink bowel goes back into the abdomen. It is not removed.\n健康的粉紅色小腸要放回腹腔，不要切除。"
    };
    info.stepMap = {
        "1. Skin incision (皮膚切開)",
        "2. Open the external oblique aponeurosis (打開外斜肌腱膜)",
        "3. Separate the hernia sac from the spermatic cord (分離疝囊與精索)",
        "4. Return the bowel and close the sac (小腸復位並縫合疝囊)",
        "5. Place and suture the mesh (放置並縫合人工網膜)"
    };
    info.takeaways = {
        "Incise parallel to and above the inguinal ligament.\n在腹股溝韌帶上方、與韌帶平行切開。",
        "The ilioinguinal nerve lies on the external oblique aponeurosis. Cutting it causes numbness and pain.\n髂腹股溝神經位在外斜肌腱膜上，切斷會造成麻木和疼痛。",
        "The spermatic cord carries the vas deferens and testicular artery. Separate the sac from it, never cut it.\n精索裡有輸精管和睪丸動脈，要把疝囊和精索分開，絕不能切斷精索。",
        "Healthy bowel in a hernia sac is returned to the abdomen, not removed.\n疝囊裡健康的小腸要放回腹腔，不要切除。",
        "Suture the mesh superficially and without tension. Deep stitches can hit the femoral vessels.\n網膜要淺層、無張力縫合，縫太深可能傷到股血管。"
    };
    return info;
}

// =====================================================================
// 病例二：急性心肌梗塞心導管手術 AMI - PCI (步驟 P1 ~ P5)
// =====================================================================

vector<SurgeryStep> buildPCISteps() {
    vector<SurgeryStep> steps;

    // ----- P1: 股動脈穿刺 -----
    Option p1Opt1 = makeOption(
        "Lateral structure (Femoral nerve)\n   外側結構（股神經）",
        MINOR, {-10, 25, 0, 0}, "",
        "Error! You hit the femoral nerve, causing severe pain and spasm.\n錯了！你刺到股神經，引起劇烈疼痛與痙攣！",
        true);
    Option p1Opt2 = makeOption(
        "Middle structure (Femoral artery)\n   中間結構（股動脈）",
        CORRECT, {0, 0, 0, 20}, "",
        "Good job! Femoral artery punctured cleanly (+20 mL blood loss).\n很棒！股動脈穿刺得很乾淨（失血 +20 mL）。",
        false);
    Option p1Opt3 = makeOption(
        "Medial structure (Femoral vein)\n   內側結構（股靜脈）",
        MINOR, {0, 15, 0, 0}, "",
        "Error! You entered the femoral vein instead of the arterial system.\n錯了！你進入股靜脈了，我們需要的是動脈系統！",
        true);

    SurgeryStep stepP1(
        "P1",
        "Femoral Access (股動脈穿刺)",
        "You prepare for right groin access (lateral to medial: Nerve, Artery, Vein). Which structure do you puncture?\n步驟一：你準備從右側腹股溝進入（由外側到內側：神經、動脈、靜脈）。你要刺入哪個結構？",
        "",
        "Remember NAVEL: the artery is in the middle.\n提示：記住口訣 NAVEL，動脈在正中間。",
        p1Opt1, p1Opt2, p1Opt3);
    steps.push_back(stepP1);

    // ----- P2: 經主動脈推進導絲 -----
    Option p2Opt1 = makeOption(
        "Advance smoothly along the main aortic lumen under fluoroscopy\n   在透視影像導引下，順著主動脈主腔平滑推進",
        CORRECT, {0, 0, 0, 0}, "",
        "Good job! Catheter safely reaches the aortic arch.\n很棒！導管安全到達主動脈弓。",
        false);
    Option p2Opt2 = makeOption(
        "Force the catheter sharply into a small side branch\n   強行把導管推進小分支血管",
        MINOR, {0, 20, -5, 0}, "",
        "Watch out! You caused arterial vasospasm! Heart rate rises and SpO2 drops.\n小心！你引起了動脈痙攣！心率上升，血氧飽和度下降。",
        true);
    Option p2Opt3 = makeOption(
        "Push the catheter rapidly without imaging guidance\n   不用影像導引，直接快速推進導管",
        MINOR, {0, 15, 0, 0}, "",
        "Error! Blind advancement irritates the vessel wall.\n錯了！未看影像亂推會刺激血管壁。",
        true);

    SurgeryStep stepP2(
        "P2",
        "Through the Aorta (通過主動脈)",
        "Advancing the guidewire from the femoral artery toward the heart, how do you navigate the aorta?\n步驟二：從股動脈推進導絲前往心臟，你要如何通過主動脈？",
        "",
        "Always see where the catheter is going.\n提示：隨時保持在透視影像監視下前進。",
        p2Opt1, p2Opt2, p2Opt3);
    steps.push_back(stepP2);

    // ----- P3: 定位冠狀動脈開口 -----
    Option p3Opt1 = makeOption(
        "Advance upward into the common carotid artery\n   順著總頸動脈向上推進",
        FATAL, {-70, 0, 0, 0}, "Massive ischemic stroke",
        "FATAL ERROR! Plaque dislodged into the carotid artery! Massive ischemic stroke!\n致命錯誤！斑塊脫落進入頸動脈，導致大面積缺血性中風！手術失敗！",
        false);
    Option p3Opt2 = makeOption(
        "Navigate past the arch branches and engage the coronary ostium\n   避開主動脈弓分支並穩定對準冠狀動脈開口",
        CORRECT, {0, 0, 0, 0}, "",
        "Good job! Catheter stably seated at the coronary ostium.\n很棒！導管穩定地定位在冠狀動脈開口。",
        false);
    Option p3Opt3 = makeOption(
        "Push the catheter past the aortic valve into the left ventricle\n   推進導管穿過主動脈瓣進入左心室",
        MODERATE, {-25, 75, 0, 0}, "Ventricular arrhythmia",
        "Watch out! Catheter irritated the left ventricle, triggering ventricular arrhythmia!\n小心！導管刺激了左心室，引發心室性心律不整！",
        true);

    SurgeryStep stepP3(
        "P3",
        "Engaging the Coronary Artery (定位冠狀動脈開口)",
        "At the aortic arch and ascending aorta, how do you position the catheter?\n步驟三：在主動脈弓和升主動脈處，你該如何定位導管？",
        "",
        "The coronary arteries start at the base of the aorta, not in the neck.\n提示：冠狀動脈開口位在升主動脈根部，不是往頸部方向。",
        p3Opt1, p3Opt2, p3Opt3);
    steps.push_back(stepP3);

    // ----- P4: 血管攝影與找出阻塞動脈 -----
    Option p4Opt1 = makeOption(
        "Left Anterior Descending artery (LAD)\n   左前降支 (LAD)",
        CORRECT, {0, 0, 0, 0}, "",
        "Good job! Proximal LAD occlusion accurately identified.\n很棒！準確辨識出近端 LAD 阻塞。",
        false);
    Option p4Opt2 = makeOption(
        "Right Coronary Artery (RCA)\n   右冠狀動脈 (RCA)",
        MINOR, {0, 25, -6, 0}, "",
        "Error! Wrong artery selected. Anterior myocardium remains ischemic!\n錯了！選錯血管了，前壁心肌仍在缺血！",
        true);
    Option p4Opt3 = makeOption(
        "Skip angiography and deploy a stent blindly\n   略過血管攝影，直接盲目置放支架",
        MINOR, {0, 20, -5, 0}, "",
        "Error! Deploying without angiography worsens hypoxia.\n錯了！沒做造影就放支架會讓缺氧惡化。",
        true);

    SurgeryStep stepP4(
        "P4",
        "Finding the Blocked Artery (找出阻塞血管)",
        "ECG shows anterior wall and septal ischemia. Contrast angiography reveals a blockage. Which artery is occluded?\n步驟四：心電圖顯示前壁與心室中隔缺血，造影顯示阻塞，是哪條動脈阻塞了？",
        "",
        "The anterior wall and septum are supplied by the left anterior descending artery.\n提示：心臟前壁與中隔主要由左前降支（LAD）供應血流。",
        p4Opt1, p4Opt2, p4Opt3);
    steps.push_back(stepP4);

    // ----- P5: 氣球擴張與支架置放 -----
    Option p5Opt1 = makeOption(
        "Inflate the balloon at nominal pressure to expand the stent\n   以標準壓力充氣擴張支架",
        CORRECT, {0, 0, 0, 0}, "",
        "Good job! Stent deployed cleanly, blood flow restored, and vitals are recovering toward normal!\n很棒！支架展開乾淨俐落，血流恢復，生命徵象正逐漸回穩！",
        false);
    Option p5Opt2 = makeOption(
        "Over-inflate the balloon at maximum pressure to crush the plaque\n   以最大壓力過度充氣，壓碎斑塊",
        FATAL, {-70, 100, 0, 0}, "Coronary rupture / tamponade",
        "FATAL ERROR! Coronary artery ruptured, causing cardiac tamponade!\n致命錯誤！冠狀動脈破裂，導致心包填塞！手術失敗！",
        false);
    Option p5Opt3 = makeOption(
        "Under-inflate the balloon briefly and pull back immediately\n   壓力不足地短暫充氣後立即撤回",
        MODERATE, {0, 25, 0, 0}, "Stent malapposition",
        "Error! Stent malapposition leaves the artery partially blocked.\n錯了！支架貼壁不良，導致動脈仍然部分阻塞。",
        true);

    SurgeryStep stepP5(
        "P5",
        "Balloon and Stent (氣球擴張與支架置放)",
        "You advance the balloon stent across the LAD blockage. How do you deploy it?\n步驟五：你將氣球支架推進通過 LAD 阻塞處了，要怎麼展開它？",
        "",
        "Use the standard pressure, not the maximum.\n提示：使用標準命名壓力（nominal pressure），不可加到極限壓力。",
        p5Opt1, p5Opt2, p5Opt3);
    steps.push_back(stepP5);

    return steps;
}

// 病例二的病人資料、術前提示、步驟流程與學習重點
CaseInfo pciCase() {
    CaseInfo info;
    info.title = "AMI - PCI (急性心肌梗塞 - 經皮冠狀動脈介入治療)";
    info.name = "Mr. Chen (陳先生)";
    info.age = 62;
    info.complaint = "Brought to the ER with crushing chest pain and cold sweats. ECG shows ST elevation in the anterior leads. Diagnosis: acute myocardial infarction (AMI), emergency PCI needed.\n因胸口壓迫性劇痛和冒冷汗被送到急診，心電圖顯示前壁導程 ST 段上升。診斷：急性心肌梗塞（AMI），需要緊急 PCI。";
    info.tips = {
        "In the groin, remember NAVEL (lateral to medial): Nerve, Artery, Vein.\n在腹股溝記住口訣 NAVEL（由外到內）：神經、動脈、靜脈。",
        "Always advance wires and catheters under imaging (fluoroscopy).\n推進導絲和導管時，一定要在透視影像導引下進行。",
        "Anterior-wall changes on the ECG point to the LAD.\n心電圖的前壁變化代表左前降支（LAD）有問題。"
    };
    info.stepMap = {
        "1. Femoral artery access (股動脈穿刺)",
        "2. Advance through the aorta (通過主動脈)",
        "3. Engage the coronary ostium (定位冠狀動脈開口)",
        "4. Angiography to find the blockage (血管攝影找出阻塞)",
        "5. Balloon and stent (氣球擴張與支架置放)"
    };
    info.takeaways = {
        "The femoral artery is the middle structure of NAVEL and a common PCI access point.\n股動脈是 NAVEL 中間的結構，是 PCI 常用的穿刺點。",
        "Catheters travel up the aorta against the blood flow, guided by fluoroscopy.\n導管在透視影像導引下，逆著血流沿主動脈往上走。",
        "The coronary ostia sit at the base of the ascending aorta, below the arch branches to the brain.\n冠狀動脈開口位在升主動脈根部，在通往腦部的主動脈弓分支下方。",
        "Anterior and septal ischemia on the ECG means the LAD is blocked.\n心電圖顯示前壁和中隔缺血，代表 LAD 阻塞。",
        "Inflate the stent balloon at nominal pressure. Too much pressure can rupture the artery.\n支架氣球要用標準壓力充氣，壓力太大可能讓動脈破裂。"
    };
    return info;
}

// =====================================================================
// 緊急止血選項（當病人大量出血時觸發）
// =====================================================================

const vector<string>& hemostasisOptions() {
    static const vector<string> options = {
        "Apply pressure and cauterize/ligate the bleeding vessel (加壓止血並電燒/結紮出血血管)",
        "Ignore the bleeding and continue (忽略出血繼續手術)",
        "Blindly clamp the surrounding tissue (盲目夾住周圍組織)"
    };
    return options;
}

// =====================================================================
// 解剖名詞查表
// =====================================================================

const vector<pair<string, string>>& glossary() {
    static const vector<pair<string, string>> terms = {
        {"Inguinal canal (腹股溝管)", "A short passage through the lower abdominal wall, just above the inguinal ligament. (位於腹股溝韌帶正上方、穿過下腹壁的短通道。)"},
        {"External oblique aponeurosis (外斜肌腱膜)", "The tough white sheet of tendon that forms the front wall of the inguinal canal. (構成腹股溝管前壁的堅韌白色腱膜。)"},
        {"Ilioinguinal nerve (髂腹股溝神經)", "A thin nerve in the inguinal canal. Cutting it causes groin numbness or pain. (走在腹股溝管內的細神經，切斷會造成鼠蹊部麻木或疼痛。)"},
        {"Spermatic cord (精索)", "The bundle holding the vas deferens and testicular vessels, running through the inguinal canal. (內含輸精管與睪丸血管的束狀結構，貫穿腹股溝管。)"},
        {"Hernia sac (疝囊)", "A pouch of abdominal lining that pushes through a weak spot and can contain bowel. (腹膜從薄弱處突出形成的囊袋，裡面可能包覆腸道。)"},
        {"Femoral vessels (股血管)", "The large artery and vein of the thigh, lying just below the inguinal ligament. (位於腹股溝韌帶正下方的大腿主要動靜脈。)"},
        {"NAVEL (腹股溝口訣)", "Groin structures from lateral to medial: Nerve, Artery, Vein, Empty space, Lymphatics. (由外到內排列：神經、動脈、靜脈、空隙、淋巴。)"},
        {"Aortic arch (主動脈弓)", "The curved top of the aorta that gives off the arteries to the head and arms. (主動脈頂端彎曲處，分出供應頭頸與上肢的動脈。)"},
        {"Ascending aorta (升主動脈)", "The first part of the aorta as it leaves the heart. (主動脈剛離開心臟的第一段。)"},
        {"Coronary ostia (冠狀動脈開口)", "The openings at the base of the aorta where the coronary arteries begin. (位於主動脈根部、左右冠狀動脈的起點開口。)"},
        {"LAD / RCA / LCX (三大冠狀動脈)", "The main coronary arteries: Left Anterior Descending, Right Coronary, Left Circumflex. (左前降支、右冠狀動脈、左迴旋支。)"},
        {"TIMI flow (TIMI 血流分級)", "A 0 to 3 scale of blood flow in a coronary artery. TIMI 3 means normal flow. (評估冠狀動脈血流暢通度的 0~3 分級，TIMI 3 代表完全恢復正常血流。)"},
        {"Stent (血管支架)", "A small metal mesh tube expanded inside a narrowed artery to keep it open. (在狹窄動脈內撐開以維持血管暢通的微型金屬網管。)"}
    };
    return terms;
}
