#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>

#include "../main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest121
{
	TEST_CLASS(UnitTest121)
	{
	public:
		TEST_METHOD(TestCanBeSqrtValue)
		{
			Assert::IsTrue(CanBeSqrtValue(0.0));
			Assert::IsTrue(CanBeSqrtValue(4.5));
			Assert::IsFalse(CanBeSqrtValue(-0.001));
			Assert::IsFalse(CanBeSqrtValue(-10.25));
		}

		TEST_METHOD(TestProcessBIN)
		{
			const char* testIn = "test_in.bin";
			const char* testOut = "test_out.bin";

			double inputData[] = { -5.5, 0.0, 3.14, -12.0, 25.0, -0.1 };
			ofstream fout(testIn, ios::binary);
			for (double val : inputData)
			{
				fout.write((char*)&val, sizeof(val));
			}
			fout.close();

			ProcessBIN(testIn, testOut);

			ifstream fin(testOut, ios::binary);
			double expected[] = { -5.5, -12.0, -0.1 };
			double actual;
			int count = 0;

			while (fin.read((char*)&actual, sizeof(actual)))
			{
				Assert::AreEqual(expected[count], actual, 1e-9);
				count++;
			}
			Assert::AreEqual(3, count);
			fin.close();

			remove(testIn);
			remove(testOut);
		}
	};
}
