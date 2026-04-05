#include "pch.h"
#include "CppUnitTest.h"
#include "../lab11.3B/Source.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab24
{
    TEST_CLASS(UnitTestLab24)
    {
    public:

        TEST_METHOD(TestAvgForComputerScience)
        {
            Student s{};
            strcpy_s(s.surname, "Ivanov");
            s.course = 2;
            s.specialty = COMPUTER_SCIENCE;
            s.physics = 5;
            s.math = 4;
            s.third.programming = 3;

            double result = avg(s);

            Assert::AreEqual(4.0, result, 0.001);
        }

        TEST_METHOD(TestAvgForInformatics)
        {
            Student s{};
            strcpy_s(s.surname, "Petrov");
            s.course = 3;
            s.specialty = INFORMATICS;
            s.physics = 5;
            s.math = 5;
            s.third.numericalMethods = 4;

            double result = avg(s);

            Assert::AreEqual(4.666666, result, 0.001);
        }

        TEST_METHOD(TestCompareStudentsByCourse)
        {
            Student a{};
            strcpy_s(a.surname, "Antonov");
            a.course = 1;
            a.specialty = COMPUTER_SCIENCE;
            a.physics = 5;
            a.math = 5;
            a.third.programming = 5;

            Student b{};
            strcpy_s(b.surname, "Bondar");
            b.course = 2;
            b.specialty = INFORMATICS;
            b.physics = 3;
            b.math = 3;
            b.third.numericalMethods = 3;

            Assert::IsTrue(compareStudents(a, b));
        }

        TEST_METHOD(TestCompareStudentsByAverage)
        {
            Student a{};
            strcpy_s(a.surname, "Antonov");
            a.course = 2;
            a.specialty = COMPUTER_SCIENCE;
            a.physics = 3;
            a.math = 3;
            a.third.programming = 3;

            Student b{};
            strcpy_s(b.surname, "Bondar");
            b.course = 2;
            b.specialty = INFORMATICS;
            b.physics = 5;
            b.math = 5;
            b.third.numericalMethods = 5;

            Assert::IsTrue(compareStudents(a, b));
        }

        TEST_METHOD(TestBuildIndexArray)
        {
            const char* filename = "test_index.dat";

            {
                ofstream fout(filename, ios::binary);

                Student s1{};
                strcpy_s(s1.surname, "Bondar");
                s1.course = 2;
                s1.specialty = COMPUTER_SCIENCE;
                s1.physics = 5;
                s1.math = 5;
                s1.third.programming = 5;

                Student s2{};
                strcpy_s(s2.surname, "Zayets");
                s2.course = 1;
                s2.specialty = INFORMATICS;
                s2.physics = 4;
                s2.math = 4;
                s2.third.numericalMethods = 4;

                Student s3{};
                strcpy_s(s3.surname, "Antonov");
                s3.course = 2;
                s3.specialty = LABOR_TRAINING;
                s3.physics = 3;
                s3.math = 3;
                s3.third.pedagogy = 3;

                fout.write(reinterpret_cast<char*>(&s1), sizeof(Student));
                fout.write(reinterpret_cast<char*>(&s2), sizeof(Student));
                fout.write(reinterpret_cast<char*>(&s3), sizeof(Student));
            }

            int idx[10];
            int count = buildIndexArray(filename, idx, 10);

            Assert::AreEqual(3, count);
            Assert::AreEqual(1, idx[0]);
            Assert::AreEqual(2, idx[1]);
            Assert::AreEqual(0, idx[2]);
        }

        TEST_METHOD(TestBinarySearchInSortedBinaryFileFound)
        {
            const char* filename = "test_search_found.dat";

            {
                ofstream fout(filename, ios::binary);

                Student s1{};
                strcpy_s(s1.surname, "Zayets");
                s1.course = 1;
                s1.specialty = COMPUTER_SCIENCE;
                s1.physics = 3;
                s1.math = 3;
                s1.third.programming = 3;

                Student s2{};
                strcpy_s(s2.surname, "Bondar");
                s2.course = 2;
                s2.specialty = INFORMATICS;
                s2.physics = 4;
                s2.math = 4;
                s2.third.numericalMethods = 4;

                Student s3{};
                strcpy_s(s3.surname, "Antonov");
                s3.course = 2;
                s3.specialty = LABOR_TRAINING;
                s3.physics = 5;
                s3.math = 5;
                s3.third.pedagogy = 5;

                fout.write(reinterpret_cast<char*>(&s1), sizeof(Student));
                fout.write(reinterpret_cast<char*>(&s2), sizeof(Student));
                fout.write(reinterpret_cast<char*>(&s3), sizeof(Student));
            }

            physicalSortBinaryFile(filename);

            int result = binarySearchInSortedBinaryFile(filename, "Bondar", 2, 4.0);

            Assert::AreEqual(1, result);
        }

        TEST_METHOD(TestBinarySearchInSortedBinaryFileNotFound)
        {
            const char* filename = "test_search_not_found.dat";

            {
                ofstream fout(filename, ios::binary);

                Student s1{};
                strcpy_s(s1.surname, "Zayets");
                s1.course = 1;
                s1.specialty = COMPUTER_SCIENCE;
                s1.physics = 3;
                s1.math = 3;
                s1.third.programming = 3;

                Student s2{};
                strcpy_s(s2.surname, "Bondar");
                s2.course = 2;
                s2.specialty = INFORMATICS;
                s2.physics = 4;
                s2.math = 4;
                s2.third.numericalMethods = 4;

                fout.write(reinterpret_cast<char*>(&s1), sizeof(Student));
                fout.write(reinterpret_cast<char*>(&s2), sizeof(Student));
            }

            physicalSortBinaryFile(filename);

            int result = binarySearchInSortedBinaryFile(filename, "Petrenko", 3, 5.0);

            Assert::AreEqual(-1, result);
        }
    };
}
