// glossary.cpp
// Implements the glossary menu. All terms are stored as plain data, in three groups:
// hernia repair, AMI - PCI surery, and general / vital sign terms.
// The definitions only explain what a word means.
// Messages shown to the player are bilingual: "English 中文".

#include <iostream>
#include <string>
#include <vector>
#include "glossary.h"

using namespace std;

// one term with its English and Chinese explaination
struct GlossaryTerm {
    string term;
    string english;
    string chinese;
};

// one menu group, for example all terms of the hernia repair
struct GlossaryGroup {
    string title;
    vector<GlossaryTerm> terms;
};

// =====================================================================
// The data
// =====================================================================

static const vector<GlossaryGroup>& getGroups() {
    static const vector<GlossaryGroup> groups = {
        {
            "Inguinal Hernia Repair 腹股溝疝氣修補",
            {
                {"Inguinal ligament (腹股溝韌帶)",
                 "A band of tough tissue running from the front of the hip bone to the pubic bone. It marks the border between the abdomen and the thigh.",
                 "從髖骨前方連到恥骨的堅韌帶狀組織，是腹部與大腿的分界。"},
                {"Inguinal canal (腹股溝管)",
                 "A short passage through the lower abdominal wall, lying just above the inguinal ligament.",
                 "穿過下腹壁、位於腹股溝韌帶正上方的短通道。"},
                {"External oblique aponeurosis (外斜肌腱膜)",
                 "The tough white sheet of tendon that forms the front wall of the inguinal canal.",
                 "構成腹股溝管前壁的堅韌白色腱膜。"},
                {"Ilioinguinal nerve (髂腹股溝神經)",
                 "A thin sensory nerve that runs along the inguinal canal and gives feeling to the skin of the groin.",
                 "沿著腹股溝管走行的細感覺神經，負責鼠蹊部皮膚的感覺。"},
                {"Spermatic cord (精索)",
                 "The bundle that holds the vas deferens, the testicular artery and other vessels. It runs through the inguinal canal.",
                 "內含輸精管、睪丸動脈等血管，貫穿腹股溝管的束狀結構。"},
                {"Vas deferens (輸精管)",
                 "The tube that carries sperm from the testis toward the urethra.",
                 "把精子從睪丸送往尿道的管道。"},
                {"Testicular artery (睪丸動脈)",
                 "The artery that supplies blood to the testis.",
                 "供應睪丸血液的動脈。"},
                {"Hernia sac (疝囊)",
                 "A pouch of abdominal lining that pushes through a weak spot in the abdominal wall. It can hold bowel.",
                 "腹膜從腹壁薄弱處突出形成的囊袋，裡面可能包覆腸道。"},
                {"Reduction (復位)",
                 "Pushing herniated tissue, such as bowel, back into the abdominal cavity.",
                 "把突出的組織（例如腸子）推回腹腔。"},
                {"Bowel resection (腸切除)",
                 "Surgically removing a section of intestine.",
                 "以手術切除一段腸子。"},
                {"Strangulation (嵌頓絞窄)",
                 "Trapped tissue loses its blood supply, which can lead to tissue death.",
                 "被卡住的組織失去血液供應，可能導致組織壞死。"},
                {"Surgical mesh (人工網膜)",
                 "A sheet of synthetic material placed over the weak area to reinforce the abdominal wall.",
                 "覆蓋在薄弱處、用來加強腹壁的人工材料。"},
                {"Tension-free repair (無張力修補)",
                 "Fixing the mesh in place without pulling the surrounding tissue tight.",
                 "固定網膜時不把周圍組織拉緊的修補方式。"},
                {"Femoral vessels (股血管)",
                 "The large artery and vein of the thigh, lying just below the inguinal ligament.",
                 "位於腹股溝韌帶正下方的大腿主要動靜脈。"}
            }
        },
        {
            "AMI - PCI 急性心肌梗塞心導管手術",
            {
                {"Acute myocardial infarction, AMI (急性心肌梗塞)",
                 "A heart attack. A coronary artery is blocked and part of the heart muscle is starved of blood.",
                 "俗稱心臟病發作。冠狀動脈阻塞，使部分心肌得不到血液。"},
                {"PCI (經皮冠狀動脈介入治療)",
                 "A procedure that reopens a blocked coronary artery with a catheter and a stent, without opening the chest.",
                 "不開胸，用導管與支架重新打通阻塞冠狀動脈的治療。"},
                {"Catheter (導管)",
                 "A thin flexible tube threaded through a blood vessel to reach the heart.",
                 "穿過血管送到心臟的細長軟管。"},
                {"Guidewire (導絲)",
                 "A thin flexible wire placed first, so the catheter can slide along it.",
                 "先送入血管、讓導管沿著它前進的細導線。"},
                {"Fluoroscopy (透視影像)",
                 "Live X-ray imaging that lets the surgeon watch the catheter move inside the body.",
                 "即時 X 光影像，讓醫師看到導管在體內的位置。"},
                {"NAVEL (腹股溝口訣)",
                 "Groin structures from lateral to medial: Nerve, Artery, Vein, Empty space, Lymphatics.",
                 "由外到內排列：神經、動脈、靜脈、空隙、淋巴。"},
                {"Femoral artery (股動脈)",
                 "The main artery of the thigh. It is the entry point for the catheter.",
                 "大腿的主要動脈，是導管進入身體的入口。"},
                {"Femoral vein (股靜脈)",
                 "The large vein of the thigh. It lies on the inner side of the femoral artery.",
                 "位於股動脈內側的大腿主要靜脈。"},
                {"Femoral nerve (股神經)",
                 "The nerve that gives feeling to the thigh and moves the thigh muscles. It lies on the outer side of the femoral artery.",
                 "負責大腿感覺與肌肉活動的神經，位於股動脈外側。"},
                {"Aorta (主動脈)",
                 "The largest artery of the body. It carries blood from the left ventricle to the rest of the body.",
                 "全身最大的動脈，把血液從左心室送往全身。"},
                {"Aortic arch (主動脈弓)",
                 "The curved top of the aorta that gives off the arteries to the head and arms.",
                 "主動脈頂端彎曲處，分出供應頭頸與上肢的動脈。"},
                {"Ascending aorta (升主動脈)",
                 "The first part of the aorta as it leaves the heart.",
                 "主動脈剛離開心臟的第一段。"},
                {"Aortic valve (主動脈瓣)",
                 "The valve between the left ventricle and the aorta.",
                 "位於左心室與主動脈之間的瓣膜。"},
                {"Left ventricle (左心室)",
                 "The main pumping chamber of the heart. It sends blood out to the body.",
                 "把血液泵向全身的心臟主要幫浦腔室。"},
                {"Common carotid artery (總頸動脈)",
                 "The artery in the neck that carries blood to the head and brain.",
                 "位於頸部、把血液送往頭部與腦的動脈。"},
                {"Stroke (中風)",
                 "Sudden damage to the brain when its blood supply is blocked, or when a brain vessel bursts.",
                 "腦部血流被阻斷或腦血管破裂，造成腦組織突然受損。"},
                {"Plaque (斑塊)",
                 "A fatty deposit on an artery wall that narrows the vessel.",
                 "動脈壁上的脂肪沉積物，會使血管變窄。"},
                {"Coronary ostia (冠狀動脈開口)",
                 "The openings at the base of the aorta where the coronary arteries begin.",
                 "位於主動脈根部、左右冠狀動脈的起點開口。"},
                {"LAD / RCA / LCX (三大冠狀動脈)",
                 "The main coronary arteries: Left Anterior Descending, Right Coronary Artery and Left Circumflex.",
                 "左前降支、右冠狀動脈、左迴旋支。"},
                {"Anterior wall and septum (前壁與中隔)",
                 "The front wall of the left ventricle, and the wall that separates the left and right ventricles.",
                 "左心室的前面壁，以及分隔左右心室的牆。"},
                {"ECG (心電圖)",
                 "A recording of the electrical activity of the heart.",
                 "記錄心臟電活動的檢查。"},
                {"Angiography (血管攝影)",
                 "X-ray imaging in which contrast dye is injected so that the blood vessels show up.",
                 "注入顯影劑，使血管在 X 光下顯現的造影檢查。"},
                {"Occlusion (阻塞)",
                 "A blockage that stops blood from flowing through a vessel.",
                 "血管被堵住，使血流中斷。"},
                {"TIMI flow (TIMI 血流分級)",
                 "A 0 to 3 scale of blood flow in a coronary artery. TIMI 3 means normal flow.",
                 "評估冠狀動脈血流暢通度的 0 到 3 分級，TIMI 3 代表血流正常。"},
                {"Balloon (氣球導管)",
                 "A small balloon on the tip of the catheter. It is inflated to expand the stent.",
                 "導管尖端的小氣球，充氣後可撐開支架。"},
                {"Nominal pressure (標準壓力)",
                 "The inflation pressure recommended by the maker of the balloon or stent.",
                 "氣球或支架製造商建議的標準充氣壓力。"},
                {"Stent (血管支架)",
                 "A small metal mesh tube expanded inside a narrowed artery to keep it open.",
                 "在狹窄動脈內撐開、維持血管暢通的微型金屬網管。"},
                {"Stent malapposition (支架貼壁不良)",
                 "The stent is not pressed fully against the artery wall, so gaps are left.",
                 "支架沒有完全貼緊血管壁，留有空隙。"},
                {"Vasospasm (血管痙攣)",
                 "A sudden tightening of a blood vessel wall that makes the vessel narrower.",
                 "血管壁突然收縮，使管腔變窄。"},
                {"Ventricular arrhythmia (心室性心律不整)",
                 "An abnormal and sometimes dangerous heart rhythm that starts in the ventricles.",
                 "起源於心室、有時相當危險的不正常心律。"},
                {"Cardiac tamponade (心包填塞)",
                 "Blood or fluid collects in the sac around the heart and squeezes it, so it cannot fill properly.",
                 "心臟外的心包囊內積血或積液，壓迫心臟使它無法正常充盈。"}
            }
        },
        {
            "General and Vital Signs 一般與生命徵象",
            {
                {"Systolic blood pressure (收縮壓)",
                 "The pressure in the arteries when the heart beats. Too low means too little blood reaches the organs.",
                 "心臟收縮時動脈內的壓力，過低代表送到器官的血液不足。"},
                {"Heart rate (心率)",
                 "The number of heartbeats per minute (bpm).",
                 "每分鐘的心跳次數。"},
                {"SpO2 (血氧飽和度)",
                 "The percentage of hemoglobin in the blood that is carrying oxygen.",
                 "血液中攜帶氧氣的血紅素所占的百分比。"},
                {"Blood loss (失血量)",
                 "The total blood lost during the surgery, in mL. An adult has about 5 liters of blood.",
                 "手術中流失的總血量（mL），成人約有 5 公升血液。"},
                {"Shock (休克)",
                 "A dangerous state in which the body does not get enough blood flow to keep the organs working.",
                 "全身血流不足、器官無法正常運作的危險狀態。"},
                {"Hypovolemic shock (低血容性休克)",
                 "Shock caused by losing too much blood or body fluid.",
                 "因大量失血或失液造成的休克。"},
                {"Cardiac arrest (心臟停止)",
                 "The heart stops pumping blood effectively.",
                 "心臟無法有效地把血液送出去。"},
                {"Hypoxia (缺氧)",
                 "Too little oxygen reaches the tissues of the body.",
                 "送到身體組織的氧氣不足。"},
                {"Ischemia (缺血)",
                 "Too little blood supply to a part of the body.",
                 "身體某個部位得到的血液供應不足。"},
                {"Necrosis (壞死)",
                 "Death of tissue, for example after its blood supply is cut off.",
                 "組織死亡，例如血液供應被切斷之後。"},
                {"Complication (併發症)",
                 "An unwanted problem caused by the surgery. They are listed in the post-op report.",
                 "手術造成的不良狀況，會列在術後報告中。"},
                {"Hemostasis (止血)",
                 "Stopping bleeding.",
                 "讓出血停止。"},
                {"Cauterize (電燒)",
                 "Sealing a bleeding vessel with heat.",
                 "用熱封住出血的血管。"},
                {"Ligate (結紮)",
                 "Tying off a vessel with thread.",
                 "用線把血管綁起來。"},
                {"Clamp (止血鉗)",
                 "A surgical tool that pinches a vessel or tissue closed.",
                 "把血管或組織夾住的手術器械。"}
            }
        }
    };
    return groups;
}

// =====================================================================
// Printing
// =====================================================================

// prints every term of one group, one term per block
static void printGroup(const GlossaryGroup& group) {
    cout << "\n===== " << group.title << " =====\n";
    for (size_t i = 0; i < group.terms.size(); ++i) {
        const GlossaryTerm& t = group.terms[i];
        cout << "\n" << t.term << "\n";
        cout << "    " << t.english << "\n";
        cout << "    " << t.chinese << "\n";
    }
}

// waits for Enter so the terms stay on the screen until the player has read them
static void waitEnter() {
    string line;
    cout << "\nPress Enter to continue... 按 Enter 繼續";
    getline(cin, line);
}

// =====================================================================
// The menu
// =====================================================================

void openGlossary() {
    const vector<GlossaryGroup>& groups = getGroups();
    int allChoice = static_cast<int>(groups.size()) + 1;    // the last menu number shows every group

    while (true) {
        cout << "\n========== GLOSSARY 術語表 ==========\n";
        for (size_t i = 0; i < groups.size(); ++i) {
            cout << "[" << (i + 1) << "] " << groups[i].title << "\n";
        }
        cout << "[" << allChoice << "] Show all terms 顯示全部術語\n";
        cout << "[0] Back to the surgery 回到手術\n";
        cout << "Choose: ";

        string line;
        if (!getline(cin, line)) {                // input closed (Ctrl+D / Ctrl+Z), just leave
            return;
        }
        if (line.empty() || line == "0") {        // Enter or 0 goes back
            return;
        }

        // only a single digit is a valid menu number
        if (line.size() != 1 || line[0] < '1' || line[0] > '9') {
            cout << "Please enter a number from 0 to " << allChoice << ". 請輸入 0 到 " << allChoice << " 的數字。\n";
            continue;
        }

        int choice = line[0] - '0';
        if (choice >= 1 && choice <= static_cast<int>(groups.size())) {
            printGroup(groups[choice - 1]);
            waitEnter();
        }
        else if (choice == allChoice) {
            for (size_t i = 0; i < groups.size(); ++i) {
                printGroup(groups[i]);
            }
            waitEnter();
        }
        else {
            cout << "Please enter a number from 0 to " << allChoice << ". 請輸入 0 到 " << allChoice << " 的數字。\n";
        }
    }
}
