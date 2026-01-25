#include <iostream>
#include <stack>
#include <string>
#include <ctime>
#include <limits>


using namespace std;

struct ThaoTac {
    int id;
    string name;
    string time;
}; //dinh nghia thao tac

stack<ThaoTac> undoStack; //luu tru thao tac theo LIFO, cac thao tac moi xep chong len
stack<ThaoTac> redoStack; // luu tru thao tac theo FIFO, khi nguoi dung undo, thi redo luu lai thao tac hientai, con undo tra ve thao tac truoc do

void thucHienThaoTac(int id, string name) {
    time_t now = time(nullptr);
    string t = ctime(&now);
    t.pop_back(); //loai bo ky tu xuong dong

    ThaoTac active = {id, name, t};   
    undoStack.push(active);

    while (!redoStack.empty()) redoStack.pop();

    cout << ">> Da thuc hien: " << name << " luc " << t << endl;
}


void undo() {
    if (!undoStack.empty()) {
        redoStack.push(undoStack.top());
        undoStack.pop();//sau khi undo thi redo phai luu lai ket qua truoc do, de khi redo con co cai tra ve
        cout << ">> Da Undo thanh cong." << endl;
    } else {
        cout << ">> Khong con thao tac nao de Undo!" << endl;
    }
}

void redo() {
    if (!redoStack.empty()) {
        undoStack.push(redoStack.top());//tra lai thao tac cho undo de hien thi
        redoStack.pop();
        cout << ">> Da Redo thanh cong." << endl;
    } else {
        cout << ">> Khong con thao tac nao de Redo!" << endl;
    }
}

void showHistory() {
    stack<ThaoTac> temp = undoStack;//stack k the hien thi het thao tac ma tra ve phan tu dau, nen dung empty de luu
    cout << "\n--- LICH SU THAO TAC (LIFO) ---" << endl;
    if(temp.empty()) cout << "(Trong)" << endl;
    while(!temp.empty()) {
        cout << "ID: " << temp.top().id << " | Ten: " << temp.top().name << " | Thoi diem: " << temp.top().time << endl;
        temp.pop();
    }
    cout << "-------------------------------\n" << endl;
}

void undoToID(int targetID) {
    if (undoStack.empty()) {
        cout << ">> Khong co thao tac nao!" << endl;
        return;
    }

    bool found = false;
    while (!undoStack.empty()) {
        if (undoStack.top().id == targetID) {
            found = true;
            break;
        }
        redoStack.push(undoStack.top());
        undoStack.pop();
    }

    if (found)
        cout << ">> Da tro ve thao tac co ID = " << targetID << endl;
    else
        cout << ">> Khong tim thay thao tac co ID = " << targetID << endl;
}
void menuUndoByID() {
    int targetID;
    showHistory();
    cout << "Nhap ID: ";
    cin >> targetID;
    undoToID(targetID);
}


int main() {
    int choice, idCount = 1;
    string name;

    while (true) {
        cout << "1. Thuc hien thao tac moi\n2. Undo\n3. Redo\n4. Xem lich su\n5. Tro ve thao tac theo ID\n6. Thoat\n ";
        string input;
        cout << "Chon: ";
        cin >> input;

        // kiểm tra có phải toàn số không
        bool isNumber = true;
        for (char c : input) {
            if (!isdigit(c)) {
                isNumber = false;
                break;
            }
        }

        if (!isNumber) {
            cout << "Thao tac khong hop le! Vui long nhap tu 1-6\n";
            continue;
        }

        choice = stoi(input);

        if (choice < 1 || choice > 6) {
            cout << "Thao tac khong hop le! Vui long nhap tu 1-6\n";
            continue;
        }

        switch (choice) {
            case 1:
                cout << "Nhap ten thao tac: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, name);
                if (name.empty()) {
             cout << ">> Khong hop le! Yeu cau nhap thao tac\n";
             break;
             }
                thucHienThaoTac(idCount++, name);
                break;

            case 2:
                undo();
                break;

            case 3:
                redo();
                break;

            case 4:
                showHistory();
                break;

            case 5:
                menuUndoByID();
                break;

            case 6:
                return 0;
        }
    }
    return 0;
}

