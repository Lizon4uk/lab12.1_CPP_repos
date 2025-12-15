#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include "../Lab_12.1_C++/functions.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab121C
{
	TEST_CLASS(UnitTestLab121C)
	{
	public:
		
        TEST_METHOD(TestProcessBinFileSimple)
        {
            const char* inputFile = "input.bin";
            const char* outputFile = "output.bin";

            std::ofstream fout(inputFile, std::ios::binary);
            int numbers[] = { 10, -5, -2, 5, 20, 0 };
            for (int x : numbers)
                fout.write((char*)&x, sizeof(x));
            fout.close();

            ProcessBinFile(inputFile, outputFile);

            std::ifstream fin(outputFile, std::ios::binary);
            int val;
            fin.read((char*)&val, sizeof(val));
            int maxNeg = val;
            fin.read((char*)&val, sizeof(val));
            int minPos = val;
            fin.close();

            Assert::AreEqual(-2, maxNeg);
            Assert::AreEqual(5, minPos);
        }
	};
}