#include "gtest/gtest.h"
#include "source/source_base/intarray.h"


// test the initialization
// 测试IntArray类的实例化，通过测试其大小、维度、各维度的大小和指针是否为空
TEST(InitializationTest,Dim2){
	using namespace std;
	using namespace ModuleBase;

	IntArray IA1;
	EXPECT_EQ(IA1.getSize(),1);
	EXPECT_EQ(IA1.getDim(),2);
	EXPECT_EQ(IA1.getBound1(),1);
	EXPECT_EQ(IA1.getBound2(),1);
	EXPECT_EQ(IA1.getBound3(),0);
	EXPECT_EQ(IA1.getBound4(),0);
	EXPECT_EQ(IA1.getBound5(),0);
	EXPECT_EQ(IA1.getBound6(),0);
	EXPECT_NE(IA1.ptr,nullptr);

}

TEST(InitializationTest,Dim3){
	using namespace std;
	using namespace ModuleBase;

	IntArray IA1(2,3,4);
	EXPECT_EQ(IA1.getSize(),24);
	EXPECT_EQ(IA1.getDim(),3);
	EXPECT_EQ(IA1.getBound1(),2);
	EXPECT_EQ(IA1.getBound2(),3);
	EXPECT_EQ(IA1.getBound3(),4);
	EXPECT_EQ(IA1.getBound4(),0);
	EXPECT_EQ(IA1.getBound5(),0);
	EXPECT_EQ(IA1.getBound6(),0);
	EXPECT_NE(IA1.ptr,nullptr);
}

TEST(InitializationTest,Dim4){
	using namespace std;
	using namespace ModuleBase;

	IntArray IA1(4,3,2,5);
	EXPECT_EQ(IA1.getSize(),120);
	EXPECT_EQ(IA1.getDim(),4);
	EXPECT_EQ(IA1.getBound1(),4);
	EXPECT_EQ(IA1.getBound2(),3);
	EXPECT_EQ(IA1.getBound3(),2);
	EXPECT_EQ(IA1.getBound4(),5);
	EXPECT_EQ(IA1.getBound5(),0);
	EXPECT_EQ(IA1.getBound6(),0);
	EXPECT_NE(IA1.ptr,nullptr);
}

TEST(InitializationTest,Dim5){
	using namespace std;
	using namespace ModuleBase;

	IntArray IA1(2,3,4,5,6);
	EXPECT_EQ(IA1.getSize(),720);
	EXPECT_EQ(IA1.getDim(),5);
	EXPECT_EQ(IA1.getBound1(),2);
	EXPECT_EQ(IA1.getBound2(),3);
	EXPECT_EQ(IA1.getBound3(),4);
	EXPECT_EQ(IA1.getBound4(),5);
	EXPECT_EQ(IA1.getBound5(),6);
	EXPECT_EQ(IA1.getBound6(),0);
	EXPECT_NE(IA1.ptr,nullptr);

}

TEST(InitializationTest,Dim6){
	using namespace std;
	using namespace ModuleBase;

	IntArray IA1(2,3,4,5,6,1);
	EXPECT_EQ(IA1.getSize(),720);
	EXPECT_EQ(IA1.getDim(),6);
	EXPECT_EQ(IA1.getBound1(),2);
	EXPECT_EQ(IA1.getBound2(),3);
	EXPECT_EQ(IA1.getBound3(),4);
	EXPECT_EQ(IA1.getBound4(),5);
	EXPECT_EQ(IA1.getBound5(),6);
	EXPECT_EQ(IA1.getBound6(),1);
	EXPECT_NE(IA1.ptr,nullptr);

}

TEST(InitializationTest,Copy){
	using namespace std;
	using namespace ModuleBase;
	
	IntArray IA2(2,3,4);
	IntArray IA1(IA2);
	EXPECT_EQ(IA1.getSize(),24);
	EXPECT_EQ(IA1.getDim(),3);
	EXPECT_EQ(IA1.getBound1(),2);
	EXPECT_EQ(IA1.getBound2(),3);
	EXPECT_EQ(IA1.getBound3(),4);
	EXPECT_EQ(IA1.getBound4(),0);
	EXPECT_EQ(IA1.getBound5(),0);
	EXPECT_EQ(IA1.getBound6(),0);
	EXPECT_NE(IA1.ptr,nullptr);

}

TEST(InitializationTest,Move){
	using namespace std;
	using namespace ModuleBase;
	
	IntArray IA2(2,3,4);
	IntArray IA1(move(IA2));
	EXPECT_EQ(IA1.getSize(),24);
	EXPECT_EQ(IA1.getDim(),3);
	EXPECT_EQ(IA1.getBound1(),2);
	EXPECT_EQ(IA1.getBound2(),3);
	EXPECT_EQ(IA1.getBound3(),4);
	EXPECT_EQ(IA1.getBound4(),0);
	EXPECT_EQ(IA1.getBound5(),0);
	EXPECT_EQ(IA1.getBound6(),0);
	EXPECT_NE(IA1.ptr,nullptr);
	
	// 检查前一个指针是否被释放
	EXPECT_EQ(IA2.getSize(),0);
	EXPECT_EQ(IA2.getDim(),0);
	EXPECT_EQ(IA2.getBound1(),0);
	EXPECT_EQ(IA2.getBound2(),0);
	EXPECT_EQ(IA2.getBound3(),0);
	EXPECT_EQ(IA2.getBound4(),0);
	EXPECT_EQ(IA2.getBound5(),0);
	EXPECT_EQ(IA2.getBound6(),0);
	EXPECT_EQ(IA2.ptr,nullptr);
}

// 测试出现不合法长度的情况
TEST(InitializationTet,InvalidInput){
	using namespace std;
	using namespace ModuleBase;
	IntArray IA1(2,2);
	IntArray IA2(0,2);
	IntArray IA3(3);
	IntArray IA4(0,2,1.2);
	IntArray IA5(2,2,0.8,1);
	IntArray IA6(2,2,1,1,-1);

	EXPECT_NE(IA1.ptr,nullptr);
	EXPECT_EQ(IA1.getSize(),4);

	EXPECT_NE(IA2.ptr,nullptr);
	EXPECT_EQ(IA2.getSize(),2);
	EXPECT_EQ(IA2.getBound1(),1);
	EXPECT_EQ(IA2.getBound2(),2);

	EXPECT_NE(IA3.ptr,nullptr);
	EXPECT_EQ(IA3.getBound1(),3);
	EXPECT_EQ(IA3.getBound2(),1);

	EXPECT_NE(IA4.ptr,nullptr);
	EXPECT_EQ(IA4.getBound3(),1);

	EXPECT_NE(IA5.ptr,nullptr);
	EXPECT_EQ(IA5.getBound3(),1);

	EXPECT_NE(IA6.ptr,nullptr);
	EXPECT_EQ(IA6.getBound5(),1);
	
}

// 测试析构函数
TEST(ClearTest,Clear){
	using namespace std;
	using namespace ModuleBase;
	IntArray IA1(2,3,4);
	EXPECT_EQ(IA1.getSize(),24);
	EXPECT_EQ(IA1.getDim(),3);
	EXPECT_EQ(IA1.getBound1(),2);
	EXPECT_EQ(IA1.getBound2(),3);
	EXPECT_EQ(IA1.getBound3(),4);
	EXPECT_EQ(IA1.getBound4(),0);
	EXPECT_EQ(IA1.getBound5(),0);
	EXPECT_EQ(IA1.getBound6(),0);
	EXPECT_NE(IA1.ptr,nullptr);
	
	IA1.~IntArray();	
	EXPECT_EQ(IA1.ptr,nullptr);
}

// 测试 create 函数
TEST(CreateTest,Create){
	using namespace std;
	using namespace ModuleBase;
	IntArray IA;
	EXPECT_EQ(IA.getSize(),1);
	EXPECT_EQ(IA.getDim(),2);
	
	IA.create(2,2);
	EXPECT_EQ(IA.getSize(),4);
	EXPECT_EQ(IA.getDim(),2);
	
	IA.create(2,1,3);
	EXPECT_EQ(IA.getSize(),6);
	EXPECT_EQ(IA.getDim(),3);

	IA.create(2,1);
	EXPECT_EQ(IA.getSize(),2);
	EXPECT_EQ(IA.getDim(),2);

	ASSERT_DEATH(IA.create(2,0),"");
	ASSERT_DEATH(IA.create(2,-1),"");
}

// 测试运算符重载
TEST(OperatorTest,Operator){
	using namespace std;
	using namespace ModuleBase;
	IntArray IA1;
	IntArray IA2(2,3,4);
	EXPECT_EQ(IA1.getSize(),1);
	EXPECT_EQ(IA1.getDim(),2);

	IA1=IA2;
	EXPECT_EQ(IA1.getSize(),24);
	EXPECT_EQ(IA1.getDim(),3);

	IA1=move(IA2);
	EXPECT_EQ(IA1.getSize(),24);
	EXPECT_EQ(IA1.getDim(),3);
	
	EXPECT_EQ(IA2.ptr,nullptr);

	IA1=5;
	for (int i=0;i<2;i=i+1){
		for (int j=0;j<3;j=j+1){
			for (int k=0;k<4;k=k+1){
				EXPECT_EQ(IA1(i,j,k),5);
			}
		}
	}

	ASSERT_DEATH(IA1(-1,0,0),"");
	ASSERT_DEATH(IA1(2,0,0),"");

	IA1=-5;
	for (int i=0;i<2;i=i+1){
		for (int j=0;j<3;j=j+1){
			for (int k=0;k<4;k=k+1){
				EXPECT_EQ(IA1(i,j,k),-5);
			}
		}
	}

	IA1=1.3;
	for (int i=0;i<2;i=i+1){
		for (int j=0;j<3;j=j+1){
			for (int k=0;k<4;k=k+1){
				EXPECT_EQ(IA1(i,j,k),1);
			}
		}
	}
}

// 测试置零函数
TEST(ZeroTest,ZeroOut){
	using namespace std;
	using namespace ModuleBase;
	IntArray IA;
	IA=2;
	IA.zero_out();
	EXPECT_EQ(IA(0,0),0);
}
	
