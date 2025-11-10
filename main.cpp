#include <iostream>
#include <string>
#include <vector>
#include <cctype>     // Потрібно для tolower
#include <windows.h>  // Потрібно для функцій SetConsoleOutputCP/SetConsoleCP

using namespace std;

// 1. Структура для одного питання
struct Question {
    string question_text;
    string options[4];
    char correct_answer;
    int points;
};

// Функція для приведення введеної відповіді до нижнього регістру
char normalize_answer(char answer) {
    return tolower(answer);
}

int main() {
    // === НАЛАШТУВАННЯ КИРИЛИЦІ (Крок 1) ===
    // Встановлення кодової сторінки для виводу (cout) на UTF-8 (65001)
    SetConsoleOutputCP(CP_UTF8);
    // Встановлення кодової сторінки для вводу (cin) на UTF-8 (65001)
    SetConsoleCP(CP_UTF8);
    // =====================================

    // 2. Масив структур (База Питань) - тепер лише 2 питання
    vector<Question> quiz = {
        {
            "Яка планета 4-та від Сонця?",
            {"а) Меркурій", "б) Марс", "в) Земля", "г) Уран"},
            'b', // 'б) Марс'
            100
        },
        {
            "Яка висота гори Еверест (приблизно, у км)?",
            {"а) 5км", "б) 10км", "в) 9км", "г) 2км"},
            'c', // 'в) 9км'
            100
        }
    };

    int total_score = 0;
    char user_answer_char;
    bool game_over = false;

    cout << "### 💰 Гра: Хто Хоче Стати Мільйонером? ###\n\n";

    // 3. Логіка Гри
    for (size_t i = 0; i < quiz.size(); ++i) {
        if (game_over) {
            break;
        }

        const Question& current_q = quiz[i];

        cout << "---" << endl;
        cout << "Питання " << i + 1 << ": " << current_q.question_text << endl;

        // Виведення варіантів відповідей
        for (int j = 0; j < 4; ++j) {
            cout << current_q.options[j] << endl;
        }

        cout << "\nОберіть правильну відповідь (а, б, в, г): ";

        if (!(cin >> user_answer_char)) {
            cout << "\nПомилка вводу. Завершення гри.\n";
            game_over = true;
            break;
        }

        char normalized_user_answer = normalize_answer(user_answer_char);

        // Перевірка відповіді
        if (normalized_user_answer == current_q.correct_answer) {
            total_score += current_q.points;
            cout << "\n✅ Правильно, ви заробили " << current_q.points << " очок!" << endl;
            cout << "Ваш поточний рахунок: " << total_score << "\n" << endl;

            if (i == 0) {
                cout << ">> Правильно, якщо ви заробили 100 очок\n";
            }

        }
        else {
            cout << "\n❌ Неправильно! Правильна відповідь: " << current_q.correct_answer << endl;
            cout << ">> На жаль, ви програли.\n";
            game_over = true;
        }
    }

    cout << "---" << endl;
    if (game_over) {
        cout << "Гра завершена. Ваш фінальний рахунок: " << total_score << " очок.\n";
    }
    else {
        cout << "🎉 Вітаємо! Ви відповіли на всі питання!\n";
        cout << "Ваш фінальний рахунок: " << total_score << " очок.\n";
    }

    return 0;
}