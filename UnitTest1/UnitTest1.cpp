#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <string>
#include "../LAB_11.2.A/lab.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestA
{
    TEST_CLASS(UnitTestA)
    {
    public:
        TEST_METHOD(TestCountMethod)
        {
            const char* filename = "test_students.dat";
            ofstream fout(filename, ios::binary);
            Student s1 = { "Shevchenko", 1, CS, 5, 5, 5 };
            Student s2 = { "Franko", 2, ME, 3, 3, 3 };
            fout.write((char*)&s1, sizeof(Student));
            fout.write((char*)&s2, sizeof(Student));
            fout.close();

            int result = Count(filename);
            Assert::AreEqual(1, result);
        }

        TEST_METHOD(TestFindMethod)
        {
            const char* filename = "test_subjects.dat";
            ofstream fout(filename, ios::binary);
            Student s1 = { "Ukrainka", 1, CS, 5, 4, 3 };
            Student s2 = { "Kotsiubynsky", 2, ME, 5, 4, 2 };
            fout.write((char*)&s1, sizeof(Student));
            fout.write((char*)&s2, sizeof(Student));
            fout.close();

            string result = Find(filename);
            Assert::AreEqual(string("Інформатика"), result);
        }
    };
}