#include "pch.h"
#include "CppUnitTest.h"

// Включаємо макрос ПЕРЕД підключенням файлу
#define UNIT_TESTING
#include "../Lab 9.2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTests
{
    TEST_CLASS(StudentTests)
    {
    public:
        // Перевірка функції отримання профільної оцінки
        TEST_METHOD(TestGetThirdGradeValue)
        {
            Student s;
            s.spec = COMPUTER_SCIENCE;
            s.thirdGrade.programming = 5;

            int result = getThirdGradeValue(s);

            Assert::AreEqual(5, result);
        }

        // Перевірка логіки сортування
        TEST_METHOD(TestSortingLogic)
        {
            const int n = 2;
            Student p[2];

            // Перший студент (має бути другим після сортування)
            p[0].lastName = L"Zebra";
            p[0].spec = COMPUTER_SCIENCE;
            p[0].thirdGrade.programming = 5;

            // Другий студент (має бути першим після сортування)
            p[1].lastName = L"Apple";
            p[1].spec = COMPUTER_SCIENCE;
            p[1].thirdGrade.programming = 5;

            sortByRules(p, n);

            // Перевіряємо, чи Apple тепер на першому місці
            Assert::AreEqual(wstring(L"Apple"), p[0].lastName);
        }
    };
}