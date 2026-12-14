#include <iostream>
#include <string>
using namespace std;

int getChoice() {
    int choice = 0;
    cout << "Enter your choice (1-3): ";
    cin >> choice;
    while (choice < 1 || choice > 3) {
        cout << "Invalid choice. Please enter a number between 1 and 3: ";
        cin >> choice;
    }
    return choice;
}

//check if patient vitalsignals are within normal range
bool PatientVitalsignals(float systolicBP, float heartRate, float oxygenSat, float cumulBL){
    if (systolicBP <= 60 || heartRate > 180 || heartRate == 0 || oxygenSat < 80 || cumulBL > 1200) {
        cout << "ALERT! Patient entered critical shock... Surgery failed \n 病人進入休克狀態... 手術失敗" << endl;
        return false; // Patient is in critical condition
    }
    return true; // Patient is in stable condition
}

//inguinal hernia surgery step

bool surgeryStep1(float &systolicBP, float &heartRate, float &oxygenSat, float &cumulBL) {
    cout << "\nStep 1: Where do you make the incision?\n步驟一：你要從哪裡下刀？\n";
    cout << "1) Parallel to the inguinal ligament\n平行於腹股溝韌帶\n";
    cout << "2) Deep vertical cut toward the femoral region\n 朝股部方向垂直切開\n";
    cout << "3) Small transverse cut near the midline\n靠近中線橫向切開\n";
    int choice = getChoice();

    if (choice == 1) {
        cout << "Good job! Clean incision with minimal bleeding.\n 很棒! 切口乾淨，幾乎沒出血" << endl;
    }
    else if (choice == 2) {
        cout << "Watch out! You nicked a vessel! Blood loss increases! \n 傷到血管了！病人開始大量失血！" << endl;
        systolicBP -= 15;
        cumulBL += 250;
    }
    else if (choice == 3) {
        cout << "Poor exposure, minor bleeding occurred.\n 手術視野不足，有輕微出血" << endl;
        systolicBP -= 10;
        cumulBL += 150;
    }

    return isPatientAlive(systolicBP, heartRate, oxygenSat, cumulBL);
}

bool surgeryStep2(float &systolicBP, float &heartRate, float &oxygenSat, float &cumulBL) {
    cout << "\nStep 2: You see the tough white external oblique aponeurosis with a thin nerve on it. How do you proceed?\n 步驟二：你看到白色的外斜肌腱膜上有一條細神經，接下來要怎麼處理？\n";
    cout << "1) Cut the thin nerve directly to clear the view\n 直接切斷細神經讓視野更清楚\n";
    cout << "2) Gently protect the nerve and incise the aponeurosis along its fibers\n 小心保護神經，順著肌纖維方向切開腱膜\n";
    cout << "3) Forcefully push the bulge back without incising\n 直接不理，不切開腱膜，把突出物塞回去\n";
    int choice = getChoice();

    if (choice == 1) {
        cout << "Error! You cut the ilioinguinal nerve! Heart rate rises from pain.\n 你切斷了髂腹股溝神經！心率因疼痛而上升" << endl;
        heartRate += 15;
    }
    else if (choice == 2) {
        cout << "Good job! Nerve protected and inguinal canal safely opened. \n 很棒喔 神經沒受傷，腹股溝管安全打開了" << endl;
    }
    else if (choice == 3) {
        cout << "Error! Forceful reduction risks internal injury. \n 強行塞回去可能會內傷..." << endl;
        systolicBP -= 10;
        heartRate += 20;
    }

    return isPatientAlive(systolicBP, heartRate, oxygenSat, cumulBL);
}

bool surgeryStep3(float &systolicBP, float &heartRate, float &oxygenSat, float &cumulBL) {
    cout << "\nStep 3: Inside the canal, you see the spermatic cord and the hernia sac. What is your next move?\n步驟三：在管腔內，你看到精索和疝囊。接下來要怎麼辦？\n";
    cout << "1) Cut the entire spermatic cord to easily remove the hernia sac\n 把整條精索切斷，移開疝氣囊\n";
    cout << "2) Carefully separate the hernia sac from the spermatic cord\n 小心分離疝囊和精索\n";
    cout << "3) Puncture the bulging sac directly with scissors\n 直接用剪刀刺破突出的囊\n";
    int choice = getChoice();

    if (choice == 1) {
        heartRate += 25;
        cout << "FATAL ERROR! Vas deferens and testicular artery transected! Surgery failed! \n 歐不！輸精管和睾丸動脈被切斷！手術失敗！" << endl;
        return false; // surgery failed, patient is in critical condition
    }
    else if (choice == 2) {
        cout << "Good job! Hernia sac cleanly separated (+30 mL blood loss). \n 很棒! 疝囊被乾淨地分離了(失血30 mL)" << endl;
        cumulBL += 30;
    }
    else if (choice == 3) {
        cout << "Watch out! You lacerated small bowel inside the sac! Blood loss increases! \n 小心! 你刺破了疝氣囊內的小腸! 失血增加!" << endl;
        systolicBP -= 25;
        cumulBL += 300;
    }

    return isPatientAlive(systolicBP, heartRate, oxygenSat, cumulBL);
}

bool surgeryStep4(float &systolicBP, float &heartRate, float &oxygenSat, float &cumulBL) {
    cout << "\nStep 4: Opening the sac reveals healthy pink small intestine. How do you manage it?\n 步驟四：打開疝囊後，看到小腸。要怎麼處理？\n";
    cout << "1) Gently return the healthy intestine to the abdomen and close the sac\n 小心地把小腸放回腹腔，然後縫合疝囊\n";
    cout << "2) Cut out (resect) the exposed segment of small intestine\n 把凸出來的小腸切掉\n";
    cout << "3) Leave the intestine inside the canal and stitch the skin closed\n 把小腸留在管腔內，直接縫合\n";
    int choice = getChoice();

    if (choice == 1) {
        cout << "Good job! Healthy bowel safely returned and hernia sac closed. \n 很棒! 小腸安全地放回腹腔，疝囊也縫合了" << endl;
    }
    else if (choice == 2) {
        cout << "FATAL ERROR! Unnecessary resection of healthy bowel! Surgery failed! \n 歐不！把健康的小腸切掉了！手術失敗！" << endl;
        return false; // surgery failed, patient is in critical condition
    }
    else if (choice == 3) {
        cout << "Error! Leaving bowel trapped in the canal risks strangulation. \n 錯誤！把小腸留在管腔內有可能會壞死。" << endl;
        heartRate += 20;
    }

    return isPatientAlive(systolicBP, heartRate, oxygenSat, cumulBL);
}

bool surgeryStep5(float &systolicBP, float &heartRate, float &oxygenSat, float &cumulBL) {
    cout << "\nStep 5: You place a mesh to reinforce the abdominal wall. How do you suture it?\n 步驟五：你放置了一片人工網膜來加強腹壁。要怎麼縫合？\n";
    cout << "1) Stitch deeply beneath the inguinal ligament for maximum hold\n 在腹股溝韌帶下方深層縫合\n";
    cout << "2) Perform superficial tension-free sutures along the ligament edge\n 在韌帶邊緣進行淺層縫合\n";
    cout << "3) Suture the mesh tightly around the spermatic cord with zero gap\n 在輸精管周圍緊密縫合網膜\n";
    int choice = getChoice();

    if (choice == 1) {
        systolicBP -= 70;
        cumulBL += 1200;
        cout << "FATAL ERROR! Needle punctured the deep femoral vessels! Massive bleeding! Surgery failed! \n 不！針頭刺破了深股動脈！大量出血！手術失敗！" << endl;
        return false; // surgery failed, patient is in critical condition
    }
    else if (choice == 2) {
        cout << "Good job! Mesh secured safely (+20 mL blood loss). \n 棒! 網膜安全固定了（增加20 mL失血）。" << endl;
        cumulBL += 20;
    }
    else if (choice == 3) {
        cout << "Error! Mesh is too tight and chokes the spermatic cord blood flow. \n 錯！網膜過緊會阻塞輸精管的血液供應。" << endl;
        heartRate += 20;
    }

    return isPatientAlive(systolicBP, heartRate, oxygenSat, cumulBL);
}

// Surgery simulation function

void surgery(float &systolicBP, float &heartRate, float &oxygenSat, float &cumulBL) {
    cout << "\n=== INGUINAL HERNIA SURGERY BEGINS ===\n";

    if (!surgeryStep1(systolicBP, heartRate, oxygenSat, cumulBL)) return;
    if (!surgeryStep2(systolicBP, heartRate, oxygenSat, cumulBL)) return;
    if (!surgeryStep3(systolicBP, heartRate, oxygenSat, cumulBL)) return;
    if (!surgeryStep4(systolicBP, heartRate, oxygenSat, cumulBL)) return;
    if (!surgeryStep5(systolicBP, heartRate, oxygenSat, cumulBL)) return;

    cout << "\n=== SURGERY COMPLETE! PATIENT SURVIVED ===\n";
    cout << "Final Systolic BP: " << systolicBP << " mmHg\n";
    cout << "Final Heart Rate: " << heartRate << " bpm\n";
    cout << "Final SpO2: " << oxygenSat << " %\n";
    cout << "Total Blood Loss: " << cumulBL << " mL\n";
}

//PCI surgery
bool pciStep1(float &systolicBP, float &heartRate, float &oxygenSat, float &cumulBL) {
    cout << "\nStep 1: You prepare for right groin access (lateral to medial: Nerve, Artery, Vein). Which structure do you puncture?\n 步驟一：你準備從右側腹股溝進入（由外側到內側：神經、動脈、靜脈）。你要刺入哪個結構？\n";
    cout << "1) Lateral structure (Femoral nerve)\n 側邊（股神經）\n";
    cout << "2) Middle structure (Femoral artery)\n 中間（股動脈）\n";
    cout << "3) Medial structure (Femoral vein)\n 內側（股靜脈）\n";
    int choice = getChoice();

    if (choice == 1) {
        cout << "Error! You hit the femoral nerve, causing severe pain and spasm. 錯了！你刺破了股神經！" << endl;
        systolicBP -= 10;
        heartRate += 25;
    }
    else if (choice == 2) {
        cout << "Good job! Femoral artery punctured cleanly (+20 mL blood loss). 很棒 股動脈刺的很乾淨" << endl;
        cumulBL += 20;
    }
    else if (choice == 3) {
        cout << "Error! You entered the femoral vein instead of the arterial system. 錯了！我們是要動脈系統！" << endl;
        heartRate += 15;
    }

    return isPatientAlive(systolicBP, heartRate, oxygenSat, cumulBL);
}

bool pciStep2(float &systolicBP, float &heartRate, float &oxygenSat, float &cumulBL) {
    cout << "\nStep 2: Advancing the guidewire from the femoral artery toward the heart, how do you navigate the aorta?\n 步驟二：從股動脈推進導絲向心臟，怎麼去主動脈？\n";
    cout << "1) Advance smoothly along the main aortic lumen under fluoroscopy\n 順著主動脈腔內平滑推進，並使用透視影像\n";
    cout << "2) Force the catheter sharply into a small side branch\n 強行把導管推進小分支血管\n";
    cout << "3) Push the catheter rapidly without imaging guidance\n 不用影像導引，直接推進導管\n";
    int choice = getChoice();

    if (choice == 1) {
        cout << "Good job! Catheter safely reaches the aortic arch. 很棒！導管安全到達主動脈弓" << endl;
    }
    else if (choice == 2) {
        cout << "Watch out! You caused arterial vasospasm! Heart rate rises and SpO2 drops. 錯了！你引起了動脈痙攣！心率上升，血氧飽和度下降" << endl;
        heartRate += 20;
        oxygenSat -= 5;
    }
    else if (choice == 3) {
        cout << "Error! Blind advancement irritates the vessel wall. 錯了！你亂推刺激了血管壁" << endl;
        heartRate += 15;
    }

    return isPatientAlive(systolicBP, heartRate, oxygenSat, cumulBL);
}

bool pciStep3(float &systolicBP, float &heartRate, float &oxygenSat, float &cumulBL) {
    cout << "\nStep 3: At the aortic arch and ascending aorta, how do you position the catheter?\n 步驟三：在主動脈弓和升主動脈，你如何定位導管？\n";
    cout << "1) Advance upward into the common carotid artery\n 順著共同頸動脈向上推進\n";
    cout << "2) Navigate past the arch branches and engage the coronary ostium\n 通過弓分支並接觸冠狀動脈開口\n";
    cout << "3) Push the catheter past the aortic valve into the left ventricle\n 推進導管通過主動脈瓣進入左心室\n";
    int choice = getChoice();

    if (choice == 1) {
        systolicBP -= 70;
        cout << "FATAL ERROR! Plaque dislodged into the carotid artery! Massive ischemic stroke! Surgery failed! 錯了！斑塊脫落進入頸動脈！大面積心肌梗塞！手術失敗！" << endl;
        return false; // failed, patient is in critical condition
    }
    else if (choice == 2) {
        cout << "Good job! Catheter stably seated at the coronary ostium. 很棒！導管穩定地定位在冠狀動脈開口。" << endl;
    }
    else if (choice == 3) {
        cout << "Watch out! Catheter irritated the left ventricle, triggering ventricular arrhythmia! 錯了！導管刺激了左心室，引發心室性心律不整！" << endl;
        systolicBP -= 25;
        heartRate += 75;
    }

    return isPatientAlive(systolicBP, heartRate, oxygenSat, cumulBL);
}

// Step 4：冠狀動脈攝影並辨識心肌梗塞血管（LAD）
bool pciStep4(float &systolicBP, float &heartRate, float &oxygenSat, float &cumulBL) {
    cout << "\nStep 4: ECG shows anterior wall and septal ischemia. Contrast angiography reveals a blockage. Which artery is occluded?\n 步驟四：心電圖顯示前壁和中隔缺血，造影顯示阻塞，是哪條動脈阻塞了？\n";
    cout << "1) Left Anterior Descending artery (LAD)\n 左前降支 (LAD)\n";
    cout << "2) Right Coronary Artery (RCA)\n 右冠狀動脈 (RCA)\n";
    cout << "3) Skip angiography and deploy a stent blindly\n 不管造影，直接置放支架了\n";
    int choice = getChoice();

    if (choice == 1) {
        cout << "Good job! Proximal LAD occlusion accurately identified. 很棒！就是LAD阻塞。" << endl;
    }
    else if (choice == 2) {
        cout << "Error! Wrong artery selected. Anterior myocardium remains ischemic! 錯了！前壁心肌還是缺血！" << endl;
        heartRate += 25;
        oxygenSat -= 6;
    }
    else if (choice == 3) {
        cout << "Error! Deploying without angiography worsens hypoxia. 錯了！不管造影直接置放支架缺氧會惡化。" << endl;
        heartRate += 20;
        oxygenSat -= 5;
    }

    return isPatientAlive(systolicBP, heartRate, oxygenSat, cumulBL);
}

// Step 5：氣球擴張與支架置放
bool pciStep5(float &systolicBP, float &heartRate, float &oxygenSat, float &cumulBL) {
    cout << "\nStep 5: You advance the balloon stent across the LAD blockage. How do you deploy it?\n 步驟五：你推進氣球支架通過LAD阻塞了，怎麼放它？\n";
    cout << "1) Inflate the balloon at nominal pressure to expand the stent\n 以標準壓力充氣擴張支架\n";
    cout << "2) Over-inflate the balloon at maximum pressure to crush the plaque\n 以最大壓力充氣，壓碎斑塊\n";
    cout << "3) Under-inflate the balloon briefly and pull back immediately\n 以最小壓力充氣，然後立即拉回\n";
    int choice = getChoice();

    if (choice == 1) {
        cout << "Good job! Stent deployed cleanly, blood flow restored, and vitals are recovering! 很棒！支架放得乾淨，血流恢復，生命徵象正在恢復！" << endl;
    }
    else if (choice == 2) {
        systolicBP -= 70;
        heartRate += 100;
        cout << "FATAL ERROR! Coronary artery ruptured, causing cardiac tamponade! Surgery failed! 錯了！冠狀動脈破裂，導致心包積液！手術失敗！" << endl;
        return false; // 直接致命失敗
    }
    else if (choice == 3) {
        cout << "Error! Stent malapposition leaves the artery partially blocked. 錯了！支架錯位導致動脈部分阻塞。" << endl;
        heartRate += 25;
    }

    return isPatientAlive(systolicBP, heartRate, oxygenSat, cumulBL);
}

// PCI surgery simulation function

void pciSurgery(float &systolicBP, float &heartRate, float &oxygenSat, float &cumulBL) {
    cout << "\n=== AMI - PCI CARDIAC CATHETERIZATION BEGINS ===\n";

    if (!pciStep1(systolicBP, heartRate, oxygenSat, cumulBL)) return;
    if (!pciStep2(systolicBP, heartRate, oxygenSat, cumulBL)) return;
    if (!pciStep3(systolicBP, heartRate, oxygenSat, cumulBL)) return;
    if (!pciStep4(systolicBP, heartRate, oxygenSat, cumulBL)) return;
    if (!pciStep5(systolicBP, heartRate, oxygenSat, cumulBL)) return;

    cout << "\n=== SURGERY COMPLETE! PATIENT SURVIVED ===\n";
    cout << "Final Systolic BP: " << systolicBP << " mmHg\n";
    cout << "Final Heart Rate: " << heartRate << " bpm\n";
    cout << "Final SpO2: " << oxygenSat << " %\n";
    cout << "Total Blood Loss: " << cumulBL << " mL\n";
}
