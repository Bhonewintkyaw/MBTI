#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// ------------------- Quiz Data -------------------
const int TOTAL_QUESTIONS = 32;
string questions[TOTAL_QUESTIONS] = {
    // E/I
    "You are invited to a weekend party with many acquaintances. Do you:",
    "During a group project, do you:",
    "When meeting new people, do you:",
    "After a long social event, do you:",
    "When attending a networking event, do you:",
    "In a team brainstorming session, do you:",
    "On a weekend, would you rather:",
    "In class or a meeting, when called on, do you:",
    // S/N
    "You are given a complex problem. Do you:",
    "When planning a project, do you:",
    "When learning a new topic, do you:",
    "In conversations, do you:",
    "When choosing a new hobby, do you:",
    "When problem-solving, do you:",
    "Do you enjoy:",
    "Do you prefer reading:",
    // T/F
    "When giving feedback, do you:",
    "In decision-making, do you:",
    "Do you find it easier to:",
    "When resolving conflicts, do you:",
    "Do you value:",
    "Do you usually:",
    "In discussions, do you:",
    "Do you prefer decisions that are:",
    // J/P
    "When starting a project, do you:",
    "Do you feel comfortable with:",
    "Do you prefer:",
    "In daily life, do you:",
    "When going on a trip, do you:",
    "Do you feel better:",
    "At work, do you:",
    "In a group activity, do you:"
};

string choiceA[TOTAL_QUESTIONS] = {
    "A) Jump into conversation, share ideas.",
    "A) Speak up, coordinate team.",
    "A) Start conversations easily.",
    "A) Feel energized after social event.",
    "A) Approach strangers actively.",
    "A) Share ideas freely.",
    "A) Go out and meet new people.",
    "A) Answer immediately, speak openly.",
    "A) Focus on facts and proven methods.",
    "A) Pay attention to details and steps.",
    "A) Prefer step-by-step instructions.",
    "A) Stick to facts and real experiences.",
    "A) Prefer practical or traditional hobby.",
    "A) Use proven methods and past experience.",
    "A) Observe the world as it is.",
    "A) Read practical guides and manuals.",
    "A) Focus on facts and logical reasoning.",
    "A) Prioritize fairness and consistency.",
    "A) Analyze situations logically.",
    "A) Solve problems objectively.",
    "A) Value truth and accuracy.",
    "A) Speak frankly and directly.",
    "A) Challenge ideas based on logic.",
    "A) Prefer rational and consistent decisions.",
    "A) Create detailed plan and follow it.",
    "A) Prefer fixed schedules and deadlines.",
    "A) Complete tasks before deadlines.",
    "A) Keep things organized and planned.",
    "A) Plan itinerary carefully.",
    "A) Feel better when decisions are made.",
    "A) Prefer structured tasks.",
    "A) Take responsibility to organize group."
};

string choiceB[TOTAL_QUESTIONS] = {
    "B) Hang back, talk with close friend.",
    "B) Listen, reflect before contributing.",
    "B) Feel comfortable in small groups.",
    "B) Need quiet time alone to recharge.",
    "B) Wait for others to approach.",
    "B) Observe first, then speak.",
    "B) Stay home with book or hobby.",
    "B) Take moment to think before answering.",
    "B) Explore imaginative solutions.",
    "B) Consider big picture, long-term vision.",
    "B) Explore abstract concepts.",
    "B) Discuss ideas and possibilities.",
    "B) Prefer creative or unconventional hobby.",
    "B) Explore innovative approaches.",
    "B) Imagine how things could be.",
    "B) Read stories, theories, abstract ideas.",
    "B) Consider recipient's feelings.",
    "B) Prioritize empathy.",
    "B) Sense what people are feeling.",
    "B) Focus on harmony and relationships.",
    "B) Value compassion and understanding.",
    "B) Choose words carefully.",
    "B) Consider emotions and context.",
    "B) Prefer personal and value-driven decisions.",
    "B) Start flexibly, adapt as you go.",
    "B) Prefer spontaneity and last-minute changes.",
    "B) Wait to see how things unfold.",
    "B) Enjoy improvising, go with flow.",
    "B) Explore spontaneously without plans.",
    "B) Feel better with open options.",
    "B) Adapt to new tasks and challenges.",
    "B) Participate flexibly in group."
};

// ------------------- MBTI Types -------------------
const int TOTAL_TYPES = 16;
string mbtiTypes[TOTAL_TYPES] = {
    "INTJ","INTP","ENTJ","ENTP","INFJ","INFP","ENFJ","ENFP",
    "ISTJ","ISFJ","ESTJ","ESFJ","ISTP","ISFP","ESTP","ESFP"
};

string typeProfiles[TOTAL_TYPES] = {
    "INTJ - Mastermind: Strategic, independent, visionary. Strengths: Insightful, decisive. Weaknesses: Perfectionistic.",
    "INTP - Thinker: Analytical, curious. Strengths: Creative, logical. Weaknesses: Indecisive.",
    "ENTJ - Commander: Decisive, leadership. Strengths: Strategic, confident. Weaknesses: Stubborn.",
    "ENTP - Debater: Energetic, witty. Strengths: Quick thinker, adaptable. Weaknesses: Argumentative.",
    "INFJ - Advocate: Insightful, empathetic. Strengths: Compassionate, creative. Weaknesses: Sensitive.",
    "INFP - Mediator: Gentle, imaginative. Strengths: Loyal, empathetic. Weaknesses: Overly idealistic.",
    "ENFJ - Teacher: Charismatic, encouraging. Strengths: Warm, persuasive. Weaknesses: Overcommitted.",
    "ENFP - Campaigner: Enthusiastic, imaginative. Strengths: Energetic, creative. Weaknesses: Scattered.",
    "ISTJ - Inspector: Responsible, organized. Strengths: Dependable, methodical. Weaknesses: Rigid.",
    "ISFJ - Nurturer: Warm, loyal. Strengths: Supportive, meticulous. Weaknesses: Overprotective.",
    "ESTJ - Executive: Efficient, structured. Strengths: Responsible, practical. Weaknesses: Stubborn.",
    "ESFJ - Caregiver: Sociable, supportive. Strengths: Friendly, loyal. Weaknesses: Controlling.",
    "ISTP - Mechanic: Calm, practical. Strengths: Observant, adaptable. Weaknesses: Impulsive.",
    "ISFP - Artist: Sensitive, expressive. Strengths: Flexible, artistic. Weaknesses: Shy.",
    "ESTP - Doer: Energetic, adventurous. Strengths: Bold, perceptive. Weaknesses: Impatient.",
    "ESFP - Performer: Fun-loving, social. Strengths: Energetic, spontaneous. Weaknesses: Distracted."
};

string funComments[TOTAL_TYPES] = {
    "Secret plan for world domination… or organizing your bookshelf.",
    "Brain like a curious cat, exploring ideas, sometimes forgetting lunch.",
    "Could organize a zombie apocalypse efficiently.",
    "Arguments are your cardio!",
    "Can almost read minds, sensing feelings easily.",
    "Imagination could fill a library.",
    "Inspires others, people might follow everywhere.",
    "Life is a playground, swinging on fun ideas.",
    "Probably has a schedule for your schedule.",
    "Quietly makes the world better every day.",
    "Could run a small country efficiently.",
    "Remembers everyone’s birthdays and favorites.",
    "Loves figuring out how things work.",
    "Notices beauty others miss.",
    "Thrives on excitement and adventure.",
    "Life is a stage, you are the main performer."
};

// ------------------- Quiz Function -------------------
string takeQuiz() {
    int E=0,I=0,S=0,N=0,T=0,F=0,J=0,P=0;
    char ans;

    for(int i=0; i<TOTAL_QUESTIONS; i++) {
        cout << "\n\033[34mQ" << i+1 << ". " << questions[i] << "\033[0m" << endl;
        cout << "\033[32m" << choiceA[i] << "\033[0m" << endl;
        cout << "\033[33m" << choiceB[i] << "\033[0m" << endl;

        while(true){
            cout << "Choice (A/B): ";
            cin >> ans;
            ans = tolower(ans);
            if(ans=='a' || ans=='b') break;
        }

        // --- Decide which dimension this question belongs to ---
        if(i < 8) {              // E/I questions
            if(ans=='a') E++; else I++;
        } else if(i < 16) {      // S/N questions
            if(ans=='a') S++; else N++;
        } else if(i < 24) {      // T/F questions
            if(ans=='a') T++; else F++;
        } else {                 // J/P questions
            if(ans=='a') J++; else P++;
        }
    }

    string type="";
    type += (E>=I ? "E":"I");
    type += (S>=N ? "S":"N");
    type += (T>=F ? "T":"F");
    type += (J>=P ? "J":"P");
    return type;
}



// ------------------- History -------------------
void saveHistory(string name, string type) {
    ofstream file("history.csv", ios::app);
    string date;
    cout << "Enter today's date (YYYY-MM-DD): ";
    cin >> date;
    file << name << "," << type << "," << date << "\n";
    file.close();
}

void viewHistory() {
    ifstream file("history.csv");
    string line;
    cout << "\n===== History =====\n";
    while(getline(file,line)) cout << line << endl;
    file.close();
}
// Delete history with confirmation (remove + recreate method)
void deleteHistory() {
    char confirm;
    cout << "Are you sure you want to delete ALL history? (Y/N): ";
    cin >> confirm;

    if(confirm == 'Y' || confirm == 'y') {
        if(remove("history.csv") == 0) {
            ofstream file("history.csv"); // recreate empty file
            file.close();
            cout << "\nAll history has been deleted successfully.\n";
        } else {
            cout << "\nNo history file found or unable to delete.\n";
        }
    } else {
        cout << "\nAction canceled. History remains unchanged.\n";
    }
}

// ------------------- Compatibility (Fortune-Teller Style) -------------------
const int TOTAL_PRED = 12;
bool usedPredictions[TOTAL_PRED] = { false };
int usedCount = 0;

void checkCompatibility() {
    string t1, t2;
    cout << "Welcome to the Mystic MBTI Matchmaker!\n";
    cout << "Enter your MBTI type: ";
    cin >> t1;
    cout << "Enter the other person's MBTI type: ";
    cin >> t2;

    int matches = 0;
    for(int i = 0; i < 4; i++)
        if(t1[i] == t2[i]) matches++;

    cout << "\nThe Cosmic Alignment Reveals...\n";
    switch(matches) {
        case 4: cout << "Destiny Twins! Your energies sync effortlessly.\n"; break;
        case 3: cout << "Strong Connection! You complement each other well.\n"; break;
        case 2: cout << "Moderate Match. Differences may create sparks or laughter.\n"; break;
        case 1: cout << "Light Connection. Unique energies make interactions interesting.\n"; break;
        default: cout << "Cosmic Challenge! Embrace patience and humor.\n";
    }

    string predictions[TOTAL_PRED] = {
        "A shared outing might be a surprise adventure depending on energy levels.",
        "One might nudge the other out of their comfort zone today.",
        "A tiny disagreement about details could lead to a clever new idea.",
        "You may discover a shared interest through contrasting viewpoints.",
        "A logical argument may end with unexpected laughter or insight.",
        "An empathetic gesture could surprise the more analytical one.",
        "A spontaneous decision might become a cherished memory.",
        "A well-planned action may pleasantly surprise the free spirit.",
        "Someone will discover a hidden talent in the other today.",
        "A lighthearted moment will strengthen your connection.",
        "Small gestures of kindness will have a bigger effect than expected.",
        "Unexpected insight could come from a simple conversation."
    };

    auto letterToNum = [](char c) -> int {
        if(c >= 'A' && c <= 'Z') return c - 'A';
        if(c >= 'a' && c <= 'z') return c - 'a';
        return 0;
    };

    int base = 0;
    for(int i = 0; i < 4; i++)
        base += letterToNum(t1[i]) * 3 + letterToNum(t2[i]) * 5;

    int indexes[3], found=0, attempt=0;
    while(found<3 && attempt<TOTAL_PRED*2){
        int idx=(base + attempt*3) % TOTAL_PRED;
        if(!usedPredictions[idx]){
            indexes[found++] = idx;
            usedPredictions[idx]=true;
            usedCount++;
        }
        attempt++;
    }
    if(found<3){
        for(int i=0;i<TOTAL_PRED && found<3;i++){
            if(!usedPredictions[i]){
                indexes[found++]=i;
                usedPredictions[i]=true;
                usedCount++;
            }
        }
    }

    if(t1[0]!=t2[0]) cout << "- Social Energy: One may recharge alone while the other seeks activity.\n";
    if(t1[1]!=t2[1]) cout << "- Big Picture vs. Details: Different perspectives can spark creative solutions.\n";
    if(t1[2]!=t2[2]) cout << "- Logic vs. Feelings: Expect playful debates or heartfelt talks.\n";
    if(t1[3]!=t2[3]) cout << "- Planning vs. Spontaneity: Adventure is found in compromise.\n";

    cout << "\nCosmic Personality Predictions:\n";
    for(int i=0;i<3;i++) cout << "- " << predictions[indexes[i]] << "\n";

    cout << "\nOverall Fortune: ";
    switch(matches){
        case 4: cout << "Your connection is legendary; even the stars take notes on your synergy.\n"; break;
        case 3: cout << "Strong rapport! Embrace quirks—they create memorable stories.\n"; break;
        case 2: cout << "Balance curiosity with patience; adventures together are full of surprises.\n"; break;
        default: cout << "Differences abound, but humor and understanding will make each moment fun and unpredictable.\n";
    }

    if(usedCount>=TOTAL_PRED){
        for(int i=0;i<TOTAL_PRED;i++) usedPredictions[i]=false;
        usedCount=0;
    }
}

// ------------------- Main -------------------
int main() {
    int choice;
    string name, type;
    do{
        cout << "\n===== \033[35mMBTI Quiz\033[0m =====\n";
        cout << "(1) Take Quiz\n";
        cout << "(2) View All Types\n";
        cout << "(3) View History\n";
        cout << "(4) Mystic MBTI Matchmaker\n";
        cout << "(5) Delete All History\n";   // <-- Added here
        cout << "(0) Exit\nChoice: ";
        cin >> choice;
        cin.ignore();

        if(choice==1){
            cout << "Enter your name: "; getline(cin,name);
            type = takeQuiz();
            int idx=-1;
            for(int i=0;i<TOTAL_TYPES;i++) if(mbtiTypes[i]==type) idx=i;
            cout << "\n" << name << ", your MBTI type: " << type << "\n";
            cout << typeProfiles[idx] << "\n";
            cout << "Fun Comment: " << funComments[idx] << "\n";
            saveHistory(name,type);
        }
        else if(choice==2){
            cout << "\n===== All MBTI Types =====\n";
            for(int i=0;i<TOTAL_TYPES;i++)
                cout << mbtiTypes[i] << ": " << typeProfiles[i] << "\nFun: " << funComments[i] << "\n\n";
        }
        else if(choice==3) viewHistory();
        else if(choice==4) checkCompatibility();
        else if(choice==5) deleteHistory();   // <-- Calls delete function
        else if(choice==0) cout << "Goodbye!\n";
        else cout << "Invalid choice.\n";
    }while(choice!=0);
    return 0;
}
