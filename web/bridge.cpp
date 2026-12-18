// bridge.cpp
// The bridge between the C++ engine and the website.
// The web page (game.js) cannot use cin/cout, so this file plays the role
// that consoleUI.cpp plays in the console game: it calls the same Surgery
// engine and hands the results to JavaScript as JSON text.
// It is compiled to WebAssembly with Emscripten (see build.bat / build.sh).

#include <emscripten/bind.h>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "../surgery.h"

using namespace std;

// ----- Small JSON helpers -----

// puts a C++ string in quotes and escapes the characters JSON does not allow
static string jsonText(const string& text) {
    string out = "\"";
    for (char c : text) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n";  break;
            case '\r': break;
            case '\t': out += "\\t";  break;
            default:   out += c;
        }
    }
    return out + "\"";
}

static string jsonList(const vector<string>& items) {
    string out = "[";
    for (size_t i = 0; i < items.size(); ++i) {
        if (i > 0) out += ",";
        out += jsonText(items[i]);
    }
    return out + "]";
}

static string jsonBool(bool value) {
    return value ? "true" : "false";
}

// ----- The game the web page talks to -----

class WebGame {
public:
    WebGame() : phase("menu") {
        static bool seeded = false;   // seed only once, like main.cpp does
        if (!seeded) {
            srand(static_cast<unsigned>(time(nullptr)));   // random case each time
            seeded = true;
        }
    }

    // caseNum: 1 = hernia, 2 = PCI, 0 = random (like the console menu)
    void start(int caseNum) {
        if (caseNum == 0) {
            caseNum = getRandomCaseNumber();
        }
        if (caseNum == 1) {
            surgery.reset(new InguinalHernia());
        } else {
            surgery.reset(new AMI_PCI());
        }
        surgery->begin();
        phase = "briefing";
    }

    // the player finished reading the briefing
    void enterOR() {
        if (surgery && phase == "briefing") {
            phase = "step";
        }
    }

    // the player picked option idx (0..2); returns what happened
    string choose(int idx) {
        if (!surgery || phase != "step") {
            return "{\"error\":\"not on a step\"}";
        }
        StepResult result = surgery->submit(idx);

        string outcome = "correct";
        if (result.outcome == OUT_RETRY)   outcome = "retry";
        if (result.outcome == OUT_ADVANCE) outcome = "advance";
        if (result.outcome == OUT_FATAL)   outcome = "fatal";

        if (result.outcome == OUT_FATAL) {
            finish();
        } else if (result.needsHemostasis) {
            phase = "bleeding";
        } else if (surgery->isOver()) {
            finish();
        }

        return "{\"outcome\":" + jsonText(outcome) +
               ",\"feedback\":" + jsonText(result.option->feedback) +
               ",\"complication\":" + jsonText(result.option->complication) +
               ",\"bleeding\":" + jsonBool(result.needsHemostasis) + "}";
    }

    // one emergency hemostasis attempt (choice 1..3)
    string hemostasis(int choice) {
        if (!surgery || phase != "bleeding") {
            return "{\"error\":\"not bleeding\"}";
        }
        HemoOutcome outcome = surgery->hemostasisAttempt(choice);
        string text = "again";
        if (outcome == HEMO_CONTROLLED) {
            text = "controlled";
            phase = "step";
            if (surgery->isOver()) {
                finish();
            }
        } else if (outcome == HEMO_FAILED) {
            text = "failed";
            finish();
        }
        return "{\"result\":" + jsonText(text) + "}";
    }

    // uses one hint; returns "" when there are none left
    string hint() {
        if (!surgery || phase != "step") {
            return "";
        }
        return surgery->takeHint();
    }

    // everything the screen needs to draw itself, as one JSON object
    string state() const {
        ostringstream out;
        out << "{\"phase\":" << jsonText(phase)
            << ",\"totalSurgeries\":" << Patient::getTotal();

        if (surgery) {
            const CaseInfo& info = surgery->getInfo();
            const Patient& patient = surgery->getPatient();
            const vitalSigns& v = patient.getVitals();

            out << ",\"surgeryTitle\":" << jsonText(info.title)
                << ",\"patient\":{\"name\":" << jsonText(info.name)
                << ",\"age\":" << info.age
                << ",\"complaint\":" << jsonText(info.complaint) << "}"
                << ",\"tips\":" << jsonList(info.tips)
                << ",\"stepMap\":" << jsonList(info.stepMap)
                << ",\"takeaways\":" << jsonList(info.takeaways)
                << ",\"vitals\":{\"bp\":" << v.getSystolicBP()
                << ",\"hr\":" << v.getHeartRate()
                << ",\"o2\":" << v.getOxygenSat()
                << ",\"bl\":" << v.getCumulBL()
                << ",\"warning\":" << jsonBool(v.isWarning()) << "}"
                << ",\"hintsLeft\":" << patient.getHintsLeft()
                << ",\"errors\":" << patient.getErrorCount()
                << ",\"complications\":" << jsonList(patient.getComplications())
                << ",\"stepNumber\":" << surgery->stepNumber()
                << ",\"stepCount\":" << surgery->stepCount()
                << ",\"hemoAttempt\":" << surgery->hemoAttemptNumber()
                << ",\"hemoOptions\":" << jsonList(hemostasisOptions())
                << ",\"failed\":" << jsonBool(surgery->isFailed())
                << ",\"failReason\":" << jsonText(surgery->getFailReason());

            if (phase == "over") {
                out << ",\"grade\":" << jsonText(string(1, surgery->grade()));
            }

            if (!surgery->isOver()) {
                const SurgeryStep& step = surgery->currentStep();
                vector<string> options;
                for (int i = 0; i < SurgeryStep::NUM_OPTIONS; ++i) {
                    options.push_back(step[i].text);
                }
                out << ",\"step\":{\"id\":" << jsonText(step.getId())
                    << ",\"title\":" << jsonText(step.getTitle())
                    << ",\"scenario\":" << jsonText(step.getScenario())
                    << ",\"options\":" << jsonList(options) << "}";
            }
        }
        out << "}";
        return out.str();
    }

    // back to the main menu
    void quit() {
        surgery.reset();
        phase = "menu";
    }

private:
    void finish() {
        phase = "over";
        surgery->finalize();   // counts the surgery once
    }

    unique_ptr<Surgery> surgery;
    string phase;   // "menu", "briefing", "step", "bleeding" or "over"
};

// the glossary terms from surgeryStep.cpp, as JSON [[term, meaning], ...]
static string glossaryJson() {
    string out = "[";
    const vector<pair<string, string>>& terms = glossary();
    for (size_t i = 0; i < terms.size(); ++i) {
        if (i > 0) out += ",";
        out += "[" + jsonText(terms[i].first) + "," + jsonText(terms[i].second) + "]";
    }
    return out + "]";
}

// tells Emscripten which C++ functions JavaScript may call
EMSCRIPTEN_BINDINGS(biosim) {
    emscripten::class_<WebGame>("WebGame")
        .constructor<>()
        .function("start", &WebGame::start)
        .function("enterOR", &WebGame::enterOR)
        .function("choose", &WebGame::choose)
        .function("hemostasis", &WebGame::hemostasis)
        .function("hint", &WebGame::hint)
        .function("state", &WebGame::state)
        .function("quit", &WebGame::quit);
    emscripten::function("glossaryJson", &glossaryJson);
}
