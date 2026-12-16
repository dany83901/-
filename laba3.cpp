#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const int MAX_WORDS = 50;
const int WORD_SIZE = 11;
const int TEXT_SIZE = 2000;

bool isLower(char c) {
    return c >= 'a' && c <= 'z';
}

bool isUpper(char c) {
    return c >= 'A' && c <= 'Z';
}

bool isLetter(char c) {
    return isLower(c) || isUpper(c);
}

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool isLetterOrDigit(char c) {
    return isLetter(c) || isDigit(c);
}

bool isSpace(char c) {
    return c == ' ' || c == '\t' || c == '\r';
}

bool isPunct(char c) {
    return c == '.' || c == ',' || c == '!' || c == '?' || c == ';' || c == ':' || c == '-';
}

char toUpper(char c) {
    if (isLower(c)) return c - 'a' + 'A';
    return c;
}

char toLower(char c) {
    if (isUpper(c)) return c - 'A' + 'a';
    return c;
}

int getLength(const char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

void copyString(char dest[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

bool readFromFile(const char name[], char text[]) {
    ifstream file(name);
    if (!file) return false;

    int n = 0;
    char c;
    while (n < TEXT_SIZE - 2 && file.get(c)) {
        if (c == '\n') c = ' ';
        text[n] = c;
        n++;
    }
    text[n] = '\0';
    return true;
}

int splitWords(const char text[], char words[][WORD_SIZE]) {
    int count = 0;
    int len = 0;
    int n = getLength(text);

    for (int i = 0; i <= n; i++) {
        if (isLetterOrDigit(text[i])) {
            if (count == MAX_WORDS || len == WORD_SIZE - 1) return -1;
            words[count][len] = toLower(text[i]);
            len++;
        }
        else if (len > 0) {
            words[count][len] = '\0';
            count++;
            len = 0;
        }
    }
    return count;
}

void removeSpaces(char text[]) {
    int n = 0;
    bool space = false;

    for (int i = 0; text[i] != '\0'; i++) {
        if (isSpace(text[i])) {
            space = true;
        }
        else {
            if (space && n > 0 && !isPunct(text[i])) {
                text[n] = ' ';
                n++;
            }
            space = false;
            text[n] = text[i];
            n++;
        }
    }
    text[n] = '\0';
}

void removePunctuation(char text[]) {
    int n = 0;
    int i = 0;

    while (text[i] != '\0') {
        if (!isPunct(text[i])) {
            text[n] = text[i];
            n++;
            i++;
        }
        else {
            char first = text[i];
            int total = 0;
            int dots = 0;
            while (isPunct(text[i])) {
                if (text[i] == '.') dots++;
                total++;
                i++;
            }
            int repeat = 1;
            if (total == 3 && dots == 3) repeat = 3;
            for (int k = 0; k < repeat; k++) {
                text[n] = first;
                n++;
            }
        }
    }
    text[n] = '\0';
}

void fixRegister(char text[]) {
    bool start = true;
    bool change = false;

    for (int i = 0; text[i] != '\0'; i++) {
        if (!isLetterOrDigit(text[i])) {
            start = true;
        }
        else if (start) {
            change = isLower(text[i]);
            if (change) text[i] = toUpper(text[i]);
            start = false;
        }
        else if (change) {
            text[i] = toLower(text[i]);
        }
    }
}

void addDot(char text[]) {
    int n = getLength(text);
    if (n > 0 && text[n - 1] == '.') return;

    if (n > 0 && isPunct(text[n - 1])) {
        text[n - 1] = '.';
    }
    else {
        text[n] = '.';
        text[n + 1] = '\0';
    }
}

void printWord(const char word[]) {
    if (word[0] == '\0') cout << "(пусто) ";
    else cout << word << ' ';
}

void printReverse(char words[][WORD_SIZE], int count) {
    cout << "  ";
    for (int i = count - 1; i >= 0; i--) printWord(words[i]);
    cout << endl;
}

bool isLess(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) i++;
    return a[i] < b[i];
}

void printSorted(char words[][WORD_SIZE], int count) {
    char copy[MAX_WORDS][WORD_SIZE];
    for (int i = 0; i < count; i++) copyString(copy[i], words[i]);

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (isLess(copy[j + 1], copy[j])) {
                char temp[WORD_SIZE];
                copyString(temp, copy[j]);
                copyString(copy[j], copy[j + 1]);
                copyString(copy[j + 1], temp);
            }
        }
    }

    cout << "  ";
    for (int i = 0; i < count; i++) printWord(copy[i]);
    cout << endl;
}

bool hasDigit(const char word[]) {
    for (int i = 0; word[i] != '\0'; i++) {
        if (isDigit(word[i])) return true;
    }
    return false;
}

bool hasLetter(const char word[]) {
    for (int i = 0; word[i] != '\0'; i++) {
        if (isLetter(word[i])) return true;
    }
    return false;
}

void printWithoutDigits(char words[][WORD_SIZE], int count) {
    int found = 0;
    cout << "  ";
    for (int i = 0; i < count; i++) {
        if (!hasDigit(words[i])) {
            printWord(words[i]);
            found++;
        }
    }
    if (found == 0) cout << "(нет подходящих слов)";
    cout << endl;
}

bool hasSameLetters(const char word[]) {
    for (int i = 0; word[i] != '\0'; i++) {
        for (int j = i + 1; word[j] != '\0'; j++) {
            if (isLetter(word[i]) && word[i] == word[j]) return true;
        }
    }
    return false;
}

void printSameLetters(char words[][WORD_SIZE], int count) {
    int found = 0;
    cout << "  ";
    for (int i = 0; i < count; i++) {
        if (hasSameLetters(words[i])) {
            printWord(words[i]);
            found++;
        }
    }
    if (found == 0) cout << "(нет подходящих слов)";
    cout << endl;
}

int firstLetter(const char word[]) {
    for (int i = 0; word[i] != '\0'; i++) {
        if (isLetter(word[i])) return i;
    }
    return -1;
}

bool firstLetterRepeats(const char word[]) {
    int first = firstLetter(word);
    if (first == -1) return false;

    for (int i = first + 1; word[i] != '\0'; i++) {
        if (word[i] == word[first]) return true;
    }
    return false;
}

void printFirstLetterRepeats(char words[][WORD_SIZE], int count) {
    int found = 0;
    cout << "  ";
    for (int i = 0; i < count; i++) {
        if (firstLetterRepeats(words[i])) {
            printWord(words[i]);
            found++;
        }
    }
    if (found == 0) cout << "(нет подходящих слов)";
    cout << endl;
}

void printGroups(char words[][WORD_SIZE], int count) {
    cout << "  ";
    for (int i = 0; i < count; i++) {
        if (!hasDigit(words[i])) printWord(words[i]);
    }
    for (int i = 0; i < count; i++) {
        if (!hasLetter(words[i])) printWord(words[i]);
    }
    for (int i = 0; i < count; i++) {
        if (hasLetter(words[i]) && hasDigit(words[i])) printWord(words[i]);
    }
    cout << endl;
}

void printCapitalized(char words[][WORD_SIZE], int count) {
    cout << "  ";
    for (int i = 0; i < count; i++) {
        char word[WORD_SIZE];
        copyString(word, words[i]);
        int first = firstLetter(word);
        if (first != -1) word[first] = toUpper(word[first]);
        printWord(word);
    }
    cout << endl;
}

void printLengths(char words[][WORD_SIZE], int count) {
    for (int i = 0; i < count; i++) {
        cout << "  " << words[i] << " — " << getLength(words[i]) << endl;
    }
}

void printWithoutChars(char words[][WORD_SIZE], int count, const char symbols[]) {
    cout << "  ";
    for (int i = 0; i < count; i++) {
        char word[WORD_SIZE];
        int n = 0;
        for (int j = 0; words[i][j] != '\0'; j++) {
            bool remove = false;
            for (int k = 0; symbols[k] != '\0'; k++) {
                if (words[i][j] == toLower(symbols[k])) remove = true;
            }
            if (!remove) {
                word[n] = words[i][j];
                n++;
            }
        }
        word[n] = '\0';
        printWord(word);
    }
    cout << endl;
}

void printDigitsAsLetters(char words[][WORD_SIZE], int count) {
    cout << "  ";
    for (int i = 0; i < count; i++) {
        char word[WORD_SIZE];
        copyString(word, words[i]);
        for (int j = 0; word[j] != '\0'; j++) {
            if (word[j] >= '1' && word[j] <= '9') word[j] = 'a' + (word[j] - '1');
        }
        printWord(word);
    }
    cout << endl;
}

void printDigitsAtEnd(char words[][WORD_SIZE], int count) {
    cout << "  ";
    for (int i = 0; i < count; i++) {
        char word[WORD_SIZE];
        int n = 0;
        for (int j = 0; words[i][j] != '\0'; j++) {
            if (!isDigit(words[i][j])) {
                word[n] = words[i][j];
                n++;
            }
        }
        for (int j = 0; words[i][j] != '\0'; j++) {
            if (isDigit(words[i][j])) {
                word[n] = words[i][j];
                n++;
            }
        }
        word[n] = '\0';
        printWord(word);
    }
    cout << endl;
}

void printVertical(char words[][WORD_SIZE], int count) {
    for (int i = 0; i < count; i++) {
        for (int j = 0; words[i][j] != '\0'; j++) {
            cout << "  " << words[i][j] << endl;
        }
        cout << endl;
    }
}

void printColumns(char words[][WORD_SIZE], int count) {
    int columns = 2;
    if (count > 20) columns = 3;

    for (int i = 0; i < count; i++) {
        cout << setw(12) << words[i];
        if ((i + 1) % columns == 0 || i == count - 1) cout << endl;
    }
}

int linearSearch(const char text[], int n, const char pattern[], int m, int result[]) {
    int count = 0;
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && text[i + j] == pattern[j]) j++;
        if (j == m) {
            result[count] = i;
            count++;
        }
    }
    return count;
}

int kmpSearch(const char text[], int n, const char pattern[], int m, int result[]) {
    if (m == 0) return 0;
    int* pi = new int[m];
    pi[0] = 0;
    for (int i = 1; i < m; i++) {
        int k = pi[i - 1];
        while (k > 0 && pattern[i] != pattern[k]) k = pi[k - 1];
        if (pattern[i] == pattern[k]) k++;
        pi[i] = k;
    }

    int count = 0;
    int j = 0;
    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j]) j = pi[j - 1];
        if (text[i] == pattern[j]) j++;
        if (j == m) {
            result[count] = i - m + 1;
            count++;
            j = pi[j - 1];
        }
    }

    delete[] pi;
    return count;
}

int boyerMooreSearch(const char text[], int n, const char pattern[], int m, int result[]) {
    if (m == 0) return 0;
    int table[256];
    for (int i = 0; i < 256; i++) table[i] = -1;
    for (int i = 0; i < m; i++) table[(unsigned char)pattern[i]] = i;

    int count = 0;
    int shift = 0;
    while (shift <= n - m) {
        int j = m - 1;
        while (j >= 0 && pattern[j] == text[shift + j]) j--;

        if (j < 0) {
            result[count] = shift;
            count++;
            shift++;
        }
        else {
            int step = j - table[(unsigned char)text[shift + j]];
            if (step < 1) step = 1;
            shift += step;
        }
    }
    return count;
}

void printPositions(const int result[], int count) {
    if (count == 0) cout << "вхождений нет";
    for (int i = 0; i < count; i++) cout << result[i] << ' ';
    cout << endl;
}

bool isSame(const int a[], int countA, const int b[], int countB) {
    if (countA != countB) return false;
    for (int i = 0; i < countA; i++) {
        if (a[i] != b[i]) return false;
    }
    return true;
}

void testSearch(const char text[], int n, const char pattern[], int m, int runs) {
    int* result1 = new int[n];
    int* result2 = new int[n];
    int* result3 = new int[n];
    int count1 = 0, count2 = 0, count3 = 0;

    auto start = chrono::steady_clock::now();
    for (int i = 0; i < runs; i++) count1 = linearSearch(text, n, pattern, m, result1);
    auto end = chrono::steady_clock::now();
    double time1 = chrono::duration<double, micro>(end - start).count() / runs;

    start = chrono::steady_clock::now();
    for (int i = 0; i < runs; i++) count2 = kmpSearch(text, n, pattern, m, result2);
    end = chrono::steady_clock::now();
    double time2 = chrono::duration<double, micro>(end - start).count() / runs;

    start = chrono::steady_clock::now();
    for (int i = 0; i < runs; i++) count3 = boyerMooreSearch(text, n, pattern, m, result3);
    end = chrono::steady_clock::now();
    double time3 = chrono::duration<double, micro>(end - start).count() / runs;

    bool same = isSame(result1, count1, result2, count2) && isSame(result1, count1, result3, count3);

    cout << setw(8) << n << setw(8) << m << setw(10) << count1
        << setw(12) << time1 << setw(12) << time2 << setw(12) << time3
        << setw(8) << (same ? "да" : "нет") << endl;

    delete[] result1;
    delete[] result2;
    delete[] result3;
}

void compareSearch() {
    int textSizes[4] = { 1000, 10000, 100000, 100000 };
    int patternSizes[4] = { 5, 10, 20, 100 };

    cout << fixed << setprecision(2);
    cout << "Время в мкс. Столбцы: длина текста, длина образца, найдено,\n";
    cout << "линейный, КМП, Бойер-Мур, совпадают ли позиции\n";
    cout << "Сложность: линейный O(n*m), КМП O(n+m), Бойер-Мур в лучшем случае O(n/m)\n";

    for (int t = 0; t < 4; t++) {
        int n = textSizes[t];
        int m = patternSizes[t];
        char* text = new char[n];
        char* pattern = new char[m];

        unsigned int x = 1;
        for (int i = 0; i < n; i++) {
            x = x * 1103515245 + 12345;
            text[i] = 'a' + (x >> 16) % 26;
        }
        for (int i = 0; i < m; i++) pattern[i] = text[n / 2 + i];

        int runs = 1000;
        if (n > 10000) runs = 100;
        testSearch(text, n, pattern, m, runs);

        delete[] text;
        delete[] pattern;
    }

    int n = 100000;
    int m = 100;
    char* text = new char[n];
    char pattern[100];
    for (int i = 0; i < n; i++) text[i] = 'a';
    for (int i = 0; i < m; i++) pattern[i] = 'a';

    cout << "Текст aaa...a, образец aa...ab:\n";
    pattern[m - 1] = 'b';
    testSearch(text, n, pattern, m, 20);

    delete[] text;
}

void frequencyAnalysis(const char text[]) {
    char letters[26];
    int freq[26];

    for (int i = 0; i < 26; i++) {
        letters[i] = 'a' + i;
        freq[i] = 0;
    }

    for (int i = 0; text[i] != '\0'; i++) {
        if (isLetter(text[i])) {
            char c = toLower(text[i]);
            freq[c - 'a']++;
        }
    }

    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 25 - i; j++) {
            if (freq[j + 1] > freq[j] || (freq[j + 1] == freq[j] && letters[j + 1] < letters[j])) {
                int tempFreq = freq[j];
                freq[j] = freq[j + 1];
                freq[j + 1] = tempFreq;

                char tempChar = letters[j];
                letters[j] = letters[j + 1];
                letters[j + 1] = tempChar;
            }
        }
    }

    bool found = false;
    cout << "  Буква | Количество\n";
    cout << "  ------+-----------\n";
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            cout << "    " << letters[i] << "   | " << freq[i] << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "  Латинских букв в тексте не найдено\n";
    }
}

// Ввод и редактирование текста. Повторяет, пока ввод не будет правильным
bool inputText(char text[], char words[][WORD_SIZE], int& count) {
    char line[TEXT_SIZE];

    while (true) {
        cout << "Способ ввода (1 - клавиатура, 2 - файл): ";
        if (!cin.getline(line, TEXT_SIZE)) return false;

        if (line[0] == '2') {
            cout << "Имя файла: ";
            if (!cin.getline(line, TEXT_SIZE)) return false;
            if (!readFromFile(line, text)) {
                cout << "Не удалось открыть файл\n";
                continue;
            }
        }
        else {
            cout << "Введите слова, в конце точка:\n";
            if (!cin.getline(text, TEXT_SIZE - 1)) return false;
        }

        removeSpaces(text);
        removePunctuation(text);
        fixRegister(text);
        addDot(text);
        cout << "После редактирования: " << text << endl;

        count = splitWords(text, words);
        if (count >= 1) return true;
        cout << "Ошибка: нужно от 1 до 50 слов не длиннее 10 символов\n";
    }
}

void runSelection(char words[][WORD_SIZE], int count) {
    cout << "1) В обратном порядке:\n";
    printReverse(words, count);
    cout << "2) В алфавитном порядке:\n";
    printSorted(words, count);
    cout << "3) Без цифр:\n";
    printWithoutDigits(words, count);
    cout << "4) С одинаковыми буквами:\n";
    printSameLetters(words, count);
    cout << "5) Первая буква встречается ещё раз:\n";
    printFirstLetterRepeats(words, count);
    cout << "6) Только буквы, затем только цифры, затем смешанные:\n";
    printGroups(words, count);
}

void runTransform(char words[][WORD_SIZE], int count) {
    char line[TEXT_SIZE];

    cout << "1) Первая буква прописная:\n";
    printCapitalized(words, count);
    cout << "2) Количество символов:\n";
    printLengths(words, count);
    cout << "3) Какие символы удалить: ";
    if (!cin.getline(line, TEXT_SIZE)) return;
    printWithoutChars(words, count, line);
    cout << "4) Цифры заменены буквами:\n";
    printDigitsAsLetters(words, count);
    cout << "5) Цифры в конце слов:\n";
    printDigitsAtEnd(words, count);
    cout << "6) Вертикально:\n";
    printVertical(words, count);
    cout << "7) В колонках:\n";
    printColumns(words, count);
}

void runSearch(const char text[]) {
    char lowerText[TEXT_SIZE];
    char line[TEXT_SIZE];

    // ищем в копии, чтобы не менять сам текст
    copyString(lowerText, text);
    for (int i = 0; lowerText[i] != '\0'; i++) lowerText[i] = toLower(lowerText[i]);

    cout << "Текст: " << lowerText << endl;
    cout << "Введите подстроку: ";
    if (!cin.getline(line, TEXT_SIZE)) return;
    for (int i = 0; line[i] != '\0'; i++) line[i] = toLower(line[i]);

    int n = getLength(lowerText);
    int m = getLength(line);
    if (m == 0) {
        cout << "Подстрока пустая\n";
        return;
    }

    int result1[TEXT_SIZE], result2[TEXT_SIZE], result3[TEXT_SIZE];
    int count1 = linearSearch(lowerText, n, line, m, result1);
    int count2 = kmpSearch(lowerText, n, line, m, result2);
    int count3 = boyerMooreSearch(lowerText, n, line, m, result3);

    cout << "Линейный: ";
    printPositions(result1, count1);
    cout << "КМП: ";
    printPositions(result2, count2);
    cout << "Бойер-Мур: ";
    printPositions(result3, count3);

    if (isSame(result1, count1, result2, count2) && isSame(result1, count1, result3, count3)) {
        cout << "Результаты совпадают\n";
    }
    else {
        cout << "Результаты не совпадают\n";
    }
}

void runFrequency() {
    char line[TEXT_SIZE];

    while (true) {
        cout << "Введите текст на латинице (пустая строка - назад в меню): ";
        if (!cin.getline(line, TEXT_SIZE) || line[0] == '\0') break;
        frequencyAnalysis(line);
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    char text[TEXT_SIZE];
    char line[TEXT_SIZE];
    char words[MAX_WORDS][WORD_SIZE];
    int count = 0;

    if (!inputText(text, words, count)) return 0;

    while (true) {
        cout << "\n--- Меню ---\n";
        cout << "1 - выборка слов\n";
        cout << "2 - преобразование слов\n";
        cout << "3 - поиск подстроки\n";
        cout << "4 - сравнение алгоритмов\n";
        cout << "5 - частотный анализ (ИДЗ №15)\n";
        cout << "6 - новый ввод текста\n";
        cout << "0 - выход\n";
        cout << "Выбор: ";
        if (!cin.getline(line, TEXT_SIZE) || line[0] == '0') break;

        if (line[0] == '1') runSelection(words, count);
        else if (line[0] == '2') runTransform(words, count);
        else if (line[0] == '3') runSearch(text);
        else if (line[0] == '4') compareSearch();
        else if (line[0] == '5') runFrequency();
        else if (line[0] == '6') {
            if (!inputText(text, words, count)) break;
        }
        else cout << "Нет такого пункта\n";
    }

    return 0;
}