#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>
#include <locale>
#include <format>
#include <string>

const int MAX_LENGTH = 1000;


void program1_charArray() {
    setlocale(LC_ALL, "RUS");
    std::cout << "\n=== ÏÐÎÃÐÀÌÌÀ 1: ÎÁÐÀÁÎÒÊÀ ÌÀÑÑÈÂÀ ÑÈÌÂÎËÎÂ ===\n";

    char str[MAX_LENGTH];
    std::cin.ignore(); 
    std::cout << "Ââåäèòå ñòðîêó: ";
    std::cin.getline(str, MAX_LENGTH);

    int sum = 0;
    int count = 0;
    bool inNumber = false;
    int currentNumber = 0;
    int length = 0;

    
    while (str[length] != '\0') {
        length++;
    }

    
    for (int i = 0; i <= length; i++) {
        if (std::isdigit(static_cast<unsigned char>(str[i]))) {
            currentNumber = currentNumber * 10 + (str[i] - '0');
            if (!inNumber) {
                inNumber = true;
                count++;
            }
        }
        else {
            if (inNumber) {
                sum += currentNumber;
                currentNumber = 0;
                inNumber = false;
            }
        }
    }

    
    char result[MAX_LENGTH + 50];
    int resultIndex = 0;

    
    for (int i = 0; i < length; i++) {
        result[resultIndex++] = str[i];
    }

   
    result[resultIndex++] = '&';

    
    char sumStr[20];
    int sumDigits = 0;
    int tempSum = sum;

    if (tempSum == 0) {
        sumStr[sumDigits++] = '0';
    }
    else {
        int temp = tempSum;
        while (temp > 0) {
            sumDigits++;
            temp /= 10;
        }

        temp = sumDigits - 1;
        while (tempSum > 0) {
            sumStr[temp--] = '0' + (tempSum % 10);
            tempSum /= 10;
        }
    }

    for (int i = 0; i < sumDigits; i++) {
        result[resultIndex++] = sumStr[i];
    }

    
    result[resultIndex++] = '&';

    
    char countStr[20];
    int countDigits = 0;
    int tempCount = count;

    if (tempCount == 0) {
        countStr[countDigits++] = '0';
    }
    else {
        int temp = tempCount;
        while (temp > 0) {
            countDigits++;
            temp /= 10;
        }

        temp = countDigits - 1;
        while (tempCount > 0) {
            countStr[temp--] = '0' + (tempCount % 10);
            tempCount /= 10;
        }
    }

    for (int i = 0; i < countDigits; i++) {
        result[resultIndex++] = countStr[i];
    }

    result[resultIndex] = '\0';

    std::cout << "\nÐåçóëüòàò: " << result << std::endl;
    std::cout << "Ñóììà ÷èñåë: " << sum << std::endl;
    std::cout << "Êîëè÷åñòâî ÷èñåë: " << count << std::endl;
    std::cout << "==============================\n";
}


void program2_cString() {
    setlocale(LC_ALL, "RUS");
    std::cout << "\n=== ÏÐÎÃÐÀÌÌÀ 2: ÎÁÐÀÁÎÒÊÀ C-ÑÒÐÎÊÈ ===\n";

    std::cin.ignore(); 
    std::cout << "Ââåäèòå ñòðîêó: ";

    char* str = new char[1000];
    std::cin.getline(str, 1000);

    int sum = 0;
    int count = 0;
    bool inNumber = false;
    int currentNumber = 0;
    int length = strlen(str);

    
    for (int i = 0; i <= length; i++) {
        if (std::isdigit(static_cast<unsigned char>(str[i]))) {
            currentNumber = currentNumber * 10 + (str[i] - '0');
            if (!inNumber) {
                inNumber = true;
                count++;
            }
        }
        else {
            if (inNumber) {
                sum += currentNumber;
                currentNumber = 0;
                inNumber = false;
            }
        }
    }

    
    char* result = new char[length + 50];
    strcpy(result, str);

    
    char buffer[50];
    sprintf(buffer, "&%d&%d", sum, count);
    strcat(result, buffer);

    std::cout << "\nÐåçóëüòàò: " << result << std::endl;
    std::cout << "Ñóììà ÷èñåë: " << sum << std::endl;
    std::cout << "Êîëè÷åñòâî ÷èñåë: " << count << std::endl;
    std::cout << "==============================\n";

    delete[] str;
    delete[] result;
}


void program3_fileProcessing() {
    setlocale(LC_ALL, "RUS");
    std::cout << "\n=== ÏÐÎÃÐÀÌÌÀ 3: ÎÁÐÀÁÎÒÊÀ ÑÒÐÎÊÈ ÈÇ ÔÀÉËÀ ===\n";

    std::cin.ignore(); 

    char inputFile[100];
    char outputFile[100];

    std::cout << "Ââåäèòå èìÿ âõîäíîãî ôàéëà: ";
    std::cin.getline(inputFile, 100);

    std::cout << "Ââåäèòå èìÿ âûõîäíîãî ôàéëà: ";
    std::cin.getline(outputFile, 100);

    
    std::ifstream inFile(inputFile);
    if (!inFile) {
        std::cerr << "Îøèáêà: íå óäàëîñü îòêðûòü ôàéë " << inputFile << std::endl;
        return;
    }

    char str[1000];
    inFile.getline(str, 1000);
    inFile.close();

    std::cout << "\nÑ÷èòàíî èç ôàéëà: " << str << std::endl;

    
    int sum = 0;
    int count = 0;
    bool inNumber = false;
    int currentNumber = 0;
    int length = strlen(str);

    for (int i = 0; i <= length; i++) {
        if (std::isdigit(static_cast<unsigned char>(str[i]))) {
            currentNumber = currentNumber * 10 + (str[i] - '0');
            if (!inNumber) {
                inNumber = true;
                count++;
            }
        }
        else {
            if (inNumber) {
                sum += currentNumber;
                currentNumber = 0;
                inNumber = false;
            }
        }
    }

    
    char result[1100];
    strcpy(result, str);

    char buffer[50];
    sprintf(buffer, "&%d&%d", sum, count);
    strcat(result, buffer);

    
    std::ofstream outFile(outputFile);
    if (!outFile) {
        std::cerr << "Îøèáêà: íå óäàëîñü ñîçäàòü ôàéë " << outputFile << std::endl;
        return;
    }

    outFile << result;
    outFile.close();

    std::cout << "\nÐåçóëüòàò çàïèñàí â ôàéë: " << outputFile << std::endl;
    std::cout << "Ñîäåðæèìîå ðåçóëüòàòà: " << result << std::endl;
    std::cout << "Ñóììà ÷èñåë: " << sum << std::endl;
    std::cout << "Êîëè÷åñòâî ÷èñåë: " << count << std::endl;
    std::cout << "==============================\n";
}


void showMenu() {
    setlocale(LC_ALL, "RUS");
    std::cout << "\n========================================\n";
    std::cout << "   ËÀÁÎÐÀÒÎÐÍÀß ÐÀÁÎÒÀ ¹1\n";
    std::cout << "   ÎÁÐÀÁÎÒÊÀ ÑÒÐÎÊÈ ÑÈÌÂÎËÎÂ\n";
    std::cout << "========================================\n";
    std::cout << "1. Îáðàáîòêà ìàññèâà ñèìâîëîâ (char[])\n";
    std::cout << "2. Îáðàáîòêà C-ñòðîêè (ñ íóëåâûì çàâåðøèòåëåì)\n";
    std::cout << "3. Îáðàáîòêà ñòðîêè èç ôàéëà\n";
    std::cout << "4. Âûõîä\n";
    std::cout << "========================================\n";
    std::cout << "Âûáåðèòå ïðîãðàììó (1-4): ";
}


int main() {
    int choice;
    setlocale(LC_ALL, "RUS");

    do {
        showMenu();
        std::cin >> choice;

        switch (choice) {
        case 1:
            program1_charArray();
            break;
        case 2:
            program2_cString();
            break;
        case 3:
            program3_fileProcessing();
            break;
        case 4:
            std::cout << "\nÂûõîä èç ïðîãðàììû...\n";
            break;
        default:
            std::cout << "\nÎøèáêà: âûáåðèòå ïóíêò îò 1 äî 4!\n";
            break;
        }

        if (choice != 4) {
            std::cout << "\nÍàæìèòå Enter äëÿ ïðîäîëæåíèÿ...";
            std::cin.ignore();
            std::cin.get();
        }

    } while (choice != 4);

    return 0;
}