// surgeryStep.cpp
// The QUESTION BOOK of the game: every step, every choice and its effect.
// Nothing here runs the game. surgery.cpp reads this data and applies the rules.
//
// Numbers are written as VitalDelta { BP, HR, SpO2, blood loss in mL }.
// Example: {-15, 0, 0, 250} means BP drops by 15 and the patient loses 250 mL of blood.

#include "surgeryStep.h"
#include <stdexcept>

// =====================================================================
// SurgeryStep class
// =====================================================================

SurgeryStep::SurgeryStep(const std::string& id, const std::string& title,
                         const std::string& scenario, const std::string& ascii,
                         const std::string& hint,
                         const Option& option1, const Option& option2, const Option& option3)
    : id(id), title(title), scenario(scenario), ascii(ascii), hint(hint) {
    options[0] = option1;
    options[1] = option2;
    options[2] = option3;
}

const std::string& SurgeryStep::getId() const       { return id; }
const std::string& SurgeryStep::getTitle() const    { return title; }
const std::string& SurgeryStep::getScenario() const { return scenario; }
const std::string& SurgeryStep::getAscii() const    { return ascii; }
const std::string& SurgeryStep::getHint() const     { return hint; }

const Option& SurgeryStep::getOption(int index) const {
    if (index < 0 || index > 2) {
        throw std::out_of_range("Choice must be 1, 2 or 3");
    }
    return options[index];
}

// Every step must have exactly one CORRECT choice
bool validateSteps(const std::vector<SurgeryStep>& steps) {
    for (const SurgeryStep& step : steps) {
        int correctCount = 0;
        for (int i = 0; i < 3; ++i) {
            if (step.getOption(i).severity == CORRECT) {
                ++correctCount;
            }
        }
        if (correctCount != 1) {
            return false;
        }
    }
    return true;
}

// =====================================================================
// Helper: builds one choice in a single line, so the fields are always
// in the same order: text, severity, effect, complication, feedback, retry
// =====================================================================

static Option makeOption(const std::string& text, Severity severity, VitalDelta delta,
                         const std::string& complication, const std::string& feedback,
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
// INGUINAL HERNIA (steps H1 to H5)
// =====================================================================

std::vector<SurgeryStep> buildHerniaSteps() {
    std::vector<SurgeryStep> steps;

    // ----- H1: skin incision -----
    steps.push_back(SurgeryStep("H1", "Skin Incision",
        "Where do you make the incision?",
        "",
        "Follow the line of the inguinal ligament and stay away from the femoral region.",
        makeOption("Parallel to the inguinal ligament",
                   CORRECT, {0, 0, 0, 0}, "",
                   "Good job! Clean incision with minimal bleeding.", false),
        makeOption("Deep vertical cut toward the femoral region",
                   MODERATE, {-15, 0, 0, 250}, "Femoral-region bleeding",
                   "Watch out! You nicked a vessel! Blood loss increases!", true),
        makeOption("Small transverse cut near the midline",
                   MINOR, {-10, 0, 0, 150}, "",
                   "Poor exposure, minor bleeding occurred.", true)));

    // ----- H2: external oblique aponeurosis and nerve -----
    steps.push_back(SurgeryStep("H2", "External Oblique Aponeurosis",
        "You see the tough white external oblique aponeurosis with a thin nerve on it. How do you proceed?",
        "",
        "The thin nerve matters. Protect it and cut along the fibers.",
        makeOption("Cut the thin nerve directly to clear the view",
                   MODERATE, {0, 15, 0, 0}, "Ilioinguinal nerve injury",
                   "Error! You cut the ilioinguinal nerve! Heart rate rises from pain.", false),
        makeOption("Gently protect the nerve and incise the aponeurosis along its fibers",
                   CORRECT, {0, 0, 0, 0}, "",
                   "Good job! Nerve protected and inguinal canal safely opened.", false),
        makeOption("Forcefully push the bulge back without incising",
                   MINOR, {-10, 20, 0, 0}, "",
                   "Error! Forceful reduction risks internal injury.", true)));

    // ----- H3: spermatic cord and hernia sac -----
    steps.push_back(SurgeryStep("H3", "Spermatic Cord and Hernia Sac",
        "Inside the canal, you see the spermatic cord and the hernia sac. What is your next move?",
        "",
        "The cord carries the vas deferens and testicular artery. Separate, do not cut.",
        makeOption("Cut the entire spermatic cord to easily remove the hernia sac",
                   FATAL, {0, 25, 0, 0}, "Vas deferens & testicular artery transection",
                   "FATAL ERROR! Vas deferens and testicular artery transected!", false),
        makeOption("Carefully separate the hernia sac from the spermatic cord",
                   CORRECT, {0, 0, 0, 30}, "",
                   "Good job! Hernia sac cleanly separated (+30 mL blood loss).", false),
        makeOption("Puncture the bulging sac directly with scissors",
                   MODERATE, {-25, 0, 0, 300}, "Small bowel laceration",
                   "Watch out! You lacerated small bowel inside the sac! Blood loss increases!", false)));

    // ----- H4: bowel inside the sac -----
    steps.push_back(SurgeryStep("H4", "Managing the Bowel",
        "Opening the sac reveals healthy pink small intestine. How do you manage it?",
        "",
        "Pink, healthy bowel can be saved.",
        makeOption("Gently return the healthy intestine to the abdomen and close the sac",
                   CORRECT, {0, 0, 0, 0}, "",
                   "Good job! Healthy bowel safely returned and hernia sac closed.", false),
        makeOption("Cut out (resect) the exposed segment of small intestine",
                   FATAL, {0, 0, 0, 0}, "Unnecessary bowel resection",
                   "FATAL ERROR! Unnecessary resection of healthy bowel!", false),
        makeOption("Leave the intestine inside the canal and stitch the skin closed",
                   MINOR, {0, 20, 0, 0}, "",
                   "Error! Leaving bowel trapped in the canal risks strangulation.", true)));

    // ----- H5: mesh repair -----
    steps.push_back(SurgeryStep("H5", "Mesh Repair",
        "You place a mesh to reinforce the abdominal wall. How do you suture it?",
        "",
        "Stay superficial. The femoral vessels lie deep below the ligament.",
        makeOption("Stitch deeply beneath the inguinal ligament for maximum hold",
                   FATAL, {-70, 0, 0, 1200}, "Femoral vessel puncture",
                   "FATAL ERROR! Needle punctured the deep femoral vessels! Massive bleeding!", false),
        makeOption("Perform superficial tension-free sutures along the ligament edge",
                   CORRECT, {0, 0, 0, 20}, "",
                   "Good job! Mesh secured safely (+20 mL blood loss).", false),
        makeOption("Suture the mesh tightly around the spermatic cord with zero gap",
                   MODERATE, {0, 20, 0, 0}, "Spermatic cord strangulation/ischemia",
                   "Error! Mesh is too tight and chokes the spermatic cord blood flow.", false)));

    return steps;
}

CaseInfo herniaCase() {
    CaseInfo info;
    info.title = "Inguinal Hernia Repair";
    info.name = "Mr. Lin";
    info.age = 55;
    info.complaint = "Long history of heavy lifting. A bulge in the right groin gets bigger "
                     "when coughing or standing and can be pushed back in. "
                     "Diagnosis: inguinal hernia.";
    info.tips = {
        "The inguinal ligament runs from the hip bone (ASIS) to the pubic tubercle. "
        "The femoral vessels lie just below it.",
        "Protect the ilioinguinal nerve and the spermatic cord.",
        "Healthy pink bowel goes back into the abdomen. It is not removed."
    };
    info.stepMap = {
        "1. Skin incision",
        "2. Open the external oblique aponeurosis",
        "3. Separate the hernia sac from the spermatic cord",
        "4. Return the bowel and close the sac",
        "5. Place and suture the mesh"
    };
    info.takeaways = {
        "Incise parallel to and above the inguinal ligament.",
        "The ilioinguinal nerve lies on the external oblique aponeurosis. Cutting it causes numbness and pain.",
        "The spermatic cord carries the vas deferens and testicular artery. Separate the sac from it, never cut it.",
        "Healthy bowel in a hernia sac is returned to the abdomen, not removed.",
        "Suture the mesh superficially and without tension. Deep stitches can hit the femoral vessels."
    };
    return info;
}

// =====================================================================
// AMI - PCI (steps P1 to P5)
// =====================================================================

std::vector<SurgeryStep> buildPCISteps() {
    std::vector<SurgeryStep> steps;

    // ----- P1: femoral access -----
    steps.push_back(SurgeryStep("P1", "Femoral Access",
        "You prepare for right groin access (lateral to medial: Nerve, Artery, Vein). "
        "Which structure do you puncture?",
        "",
        "Remember NAVEL: the artery is in the middle.",
        makeOption("Lateral structure (Femoral nerve)",
                   MINOR, {-10, 25, 0, 0}, "",
                   "Error! You hit the femoral nerve, causing severe pain and spasm.", true),
        makeOption("Middle structure (Femoral artery)",
                   CORRECT, {0, 0, 0, 20}, "",
                   "Good job! Femoral artery punctured cleanly (+20 mL blood loss).", false),
        makeOption("Medial structure (Femoral vein)",
                   MINOR, {0, 15, 0, 0}, "",
                   "Error! You entered the femoral vein instead of the arterial system.", true)));

    // ----- P2: through the aorta -----
    steps.push_back(SurgeryStep("P2", "Through the Aorta",
        "Advancing the guidewire from the femoral artery toward the heart, how do you navigate the aorta?",
        "",
        "Always see where the catheter is going.",
        makeOption("Advance smoothly along the main aortic lumen under fluoroscopy",
                   CORRECT, {0, 0, 0, 0}, "",
                   "Good job! Catheter safely reaches the aortic arch.", false),
        makeOption("Force the catheter sharply into a small side branch",
                   MINOR, {0, 20, -5, 0}, "",
                   "Watch out! You caused arterial vasospasm! Heart rate rises and SpO2 drops.", true),
        makeOption("Push the catheter rapidly without imaging guidance",
                   MINOR, {0, 15, 0, 0}, "",
                   "Error! Blind advancement irritates the vessel wall.", true)));

    // ----- P3: engaging the coronary artery -----
    steps.push_back(SurgeryStep("P3", "Engaging the Coronary Artery",
        "At the aortic arch and ascending aorta, how do you position the catheter?",
        "",
        "The coronary arteries start at the base of the aorta, not in the neck.",
        makeOption("Advance upward into the common carotid artery",
                   FATAL, {-70, 0, 0, 0}, "Massive ischemic stroke",
                   "FATAL ERROR! Plaque dislodged into the carotid artery! Massive ischemic stroke!", false),
        makeOption("Navigate past the arch branches and engage the coronary ostium",
                   CORRECT, {0, 0, 0, 0}, "",
                   "Good job! Catheter stably seated at the coronary ostium.", false),
        makeOption("Push the catheter past the aortic valve into the left ventricle",
                   MODERATE, {-25, 75, 0, 0}, "Ventricular arrhythmia",
                   "Watch out! Catheter irritated the left ventricle, triggering ventricular arrhythmia!", true)));

    // ----- P4: finding the blocked artery -----
    steps.push_back(SurgeryStep("P4", "Finding the Blocked Artery",
        "ECG shows anterior wall and septal ischemia. Contrast angiography reveals a blockage. "
        "Which artery is occluded?",
        "",
        "The anterior wall and septum are supplied by the left anterior descending artery.",
        makeOption("Left Anterior Descending artery (LAD)",
                   CORRECT, {0, 0, 0, 0}, "",
                   "Good job! Proximal LAD occlusion accurately identified.", false),
        makeOption("Right Coronary Artery (RCA)",
                   MINOR, {0, 25, -6, 0}, "",
                   "Error! Wrong artery selected. Anterior myocardium remains ischemic!", true),
        makeOption("Skip angiography and deploy a stent blindly",
                   MINOR, {0, 20, -5, 0}, "",
                   "Error! Deploying without angiography worsens hypoxia.", true)));

    // ----- P5: balloon and stent -----
    steps.push_back(SurgeryStep("P5", "Balloon and Stent",
        "You advance the balloon stent across the LAD blockage. How do you deploy it?",
        "",
        "Use the standard pressure, not the maximum.",
        makeOption("Inflate the balloon at nominal pressure to expand the stent",
                   CORRECT, {0, 0, 0, 0}, "",
                   "Good job! Stent deployed cleanly, blood flow restored, and vitals are recovering toward normal!", false),
        makeOption("Over-inflate the balloon at maximum pressure to crush the plaque",
                   FATAL, {-70, 100, 0, 0}, "Coronary rupture / tamponade",
                   "FATAL ERROR! Coronary artery ruptured, causing cardiac tamponade!", false),
        makeOption("Under-inflate the balloon briefly and pull back immediately",
                   MODERATE, {0, 25, 0, 0}, "Stent malapposition",
                   "Error! Stent malapposition leaves the artery partially blocked.", true)));

    return steps;
}

CaseInfo pciCase() {
    CaseInfo info;
    info.title = "AMI - PCI";
    info.name = "Mr. Chen";
    info.age = 62;
    info.complaint = "Brought to the ER with crushing chest pain and cold sweats. "
                     "ECG shows ST elevation in the anterior leads. "
                     "Diagnosis: acute myocardial infarction (AMI), emergency PCI needed.";
    info.tips = {
        "In the groin, remember NAVEL (lateral to medial): Nerve, Artery, Vein.",
        "Always advance wires and catheters under imaging (fluoroscopy).",
        "Anterior-wall changes on the ECG point to the LAD."
    };
    info.stepMap = {
        "1. Femoral artery access",
        "2. Advance through the aorta",
        "3. Engage the coronary ostium",
        "4. Angiography to find the blockage",
        "5. Balloon and stent"
    };
    info.takeaways = {
        "The femoral artery is the middle structure of NAVEL and a common PCI access point.",
        "Catheters travel up the aorta against the blood flow, guided by fluoroscopy.",
        "The coronary ostia sit at the base of the ascending aorta, below the arch branches to the brain.",
        "Anterior and septal ischemia on the ECG means the LAD is blocked.",
        "Inflate the stent balloon at nominal pressure. Too much pressure can rupture the artery."
    };
    return info;
}

// =====================================================================
// Emergency hemostasis choices (used when the patient is bleeding)
// =====================================================================

const std::vector<std::string>& hemostasisOptions() {
    static const std::vector<std::string> options = {
        "Apply pressure and cauterize/ligate the bleeding vessel",
        "Ignore the bleeding and continue",
        "Blindly clamp the surrounding tissue"
    };
    return options;
}

// =====================================================================
// Glossary: 13 anatomy terms with a one-line explanation
// =====================================================================

const std::vector<std::pair<std::string, std::string>>& glossary() {
    static const std::vector<std::pair<std::string, std::string>> terms = {
        {"Inguinal canal", "A short passage through the lower abdominal wall, just above the inguinal ligament."},
        {"External oblique aponeurosis", "The tough white sheet of tendon that forms the front wall of the inguinal canal."},
        {"Ilioinguinal nerve", "A thin nerve in the inguinal canal. Cutting it causes groin numbness or pain."},
        {"Spermatic cord", "The bundle holding the vas deferens and testicular vessels, running through the inguinal canal."},
        {"Hernia sac", "A pouch of abdominal lining that pushes through a weak spot and can contain bowel."},
        {"Femoral vessels", "The large artery and vein of the thigh, lying just below the inguinal ligament."},
        {"NAVEL", "Groin structures from lateral to medial: Nerve, Artery, Vein, Empty space, Lymphatics."},
        {"Aortic arch", "The curved top of the aorta that gives off the arteries to the head and arms."},
        {"Ascending aorta", "The first part of the aorta as it leaves the heart."},
        {"Coronary ostia", "The openings at the base of the aorta where the coronary arteries begin."},
        {"LAD / RCA / LCX", "The main coronary arteries: Left Anterior Descending, Right Coronary, Left Circumflex."},
        {"TIMI flow", "A 0 to 3 scale of blood flow in a coronary artery. TIMI 3 means normal flow."},
        {"Stent", "A small metal mesh tube expanded inside a narrowed artery to keep it open."}
    };
    return terms;
}
