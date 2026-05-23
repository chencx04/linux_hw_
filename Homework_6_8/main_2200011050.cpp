// IntArray Homework

#include "source/source_base/intarray.h"
#include <vector>
#include <string>

using namespace ModuleBase;
using namespace std;


// 求输出bound的字符串
string getprintbound(vector<int> bound){
string printb={};
for (int i=0;bound[i]>0&&i<bound.size();i=i+1){
string s={};
if (i!=0){
s=", ";
}
s=s+to_string(bound[i]);
printb=printb+s;
}
printb="[ "+printb+" ]";
return printb;
}


int main(){

// Tasks
// Task 1: Default Constructor
int dim=0; // the default constructor
vector<int> a={};
IntArray IA1;
cout<<"Task 1: size = "<<IA1.getSize()<<", dimension = "<<IA1.getDim()<<endl;


// Task 2: 2D Array Constructor
dim=2;
a={3,2};
IntArray IA2(3,2);
vector<int> bound2={IA2.getBound1(),IA2.getBound2()};
cout<<"Task 2: size = "<<IA2.getSize()<<", dimension = "<<IA2.getDim()<<", bounds = "<<getprintbound(bound2)<<endl;


// Task 3: 3D Array Constructor
dim=3;
a={2,3,4};
IntArray IA3(2,3,4);
vector<int> bound3={IA3.getBound1(),IA3.getBound2(),IA3.getBound3()};
cout<<"Task 3: size = "<<IA3.getSize()<<", dimension = "<<IA3.getDim()<<", bounds = "<<getprintbound(bound3)<<endl;


// Task 4: create() Method
IntArray IA4;
IA4.create(4,3);
vector<int> bound4={IA4.getBound1(),IA4.getBound2()};
cout<<"Task 4: size = "<<IA4.getSize()<<", dimension = "<<IA4.getDim()<<", bounds = "<<getprintbound(bound4)<<endl;


// Task 5: Element Access and Assignment
dim=2;
a={2,2};
IntArray IA5(2,2);
for (int i=0;i<IA5.getSize();i=i+1){
IA5.ptr[i]=i+1;
}
cout<<"Task 5: assign integer values to each element."<<endl;
cout<<"        all elements of the IntArray object:"<<endl;
cout<<"  ";// 用于对齐
cout<<setw(10)<<" ";
cout<<setw(10)<<"dim2:";
cout<<setw(10)<<"0";
cout<<setw(11)<<"1"; // 输出维度2（列）的编号
cout<<"\n";
cout<<"  ";
cout<<setw(10)<<"dim1"<<endl;
for (int i=0;i<a[0];i=i+1){
	cout<<"  ";
	cout<<setw(10)<<i;
	cout<<setw(10)<<" ";
	for (int j=0;j<a[1];j=j+1){
		cout<<setw(10);
		cout<<IA5(i,j);
		cout<<";";
		}
	cout<<"\n";
	}
cout<<endl;


// Task 6: Assignment Operator with Scalar
dim=2;
a={2,2};
IntArray IA6(2,2);
int right=5;
IA6=right;
cout<<"Task 6: assign a scalar values (value = "<<right<<") to all elements."<<endl;
cout<<"        all elements of the IntArray object:"<<endl;
cout<<"  ";// 用于对齐
cout<<setw(10)<<" ";
cout<<setw(10)<<"dim2:";
cout<<setw(10)<<"0";
cout<<setw(11)<<"1"; // 输出维度2（列）的编号
cout<<"\n";
cout<<"  ";
cout<<setw(10)<<"dim1"<<endl;
for (int i=0;i<a[0];i=i+1){
	cout<<"  ";
	cout<<setw(10)<<i;
	cout<<setw(10)<<" ";
	for (int j=0;j<a[1];j=j+1){
		cout<<setw(10);
		cout<<IA6(i,j);
		cout<<";";
		}
	cout<<"\n";
	}
cout<<endl;


// Task 7: zero_out() Method
dim=2;
a={2,2};
IntArray IA7(2,2);
right = 1;
IA7=right;
IA7.zero_out();
cout<<"Task 7: call zero_out() method."<<endl;
cout<<"        all elements of the IntArray object:"<<endl;
cout<<"  ";// 用于对齐
cout<<setw(10)<<" ";
cout<<setw(10)<<"dim2:";
cout<<setw(10)<<"0";
cout<<setw(11)<<"1"; // 输出维度2（列）的编号
cout<<"\n";
cout<<"  ";
cout<<setw(10)<<"dim1"<<endl;
for (int i=0;i<a[0];i=i+1){
	cout<<"  ";
	cout<<setw(10)<<i;
	cout<<setw(10)<<" ";
	for (int j=0;j<a[1];j=j+1){
		cout<<setw(10);
		cout<<IA7(i,j);
		cout<<";";
		}
	cout<<"\n";
	}
cout<<endl;


// Task 8: Copy Constructor
dim=2;
a={2,2};
IntArray IA8(2,2);
for (int i=0;i<IA8.getSize();i=i+1){
IA8.ptr[i]=i*i;
}
IntArray IA8_copy=IA8;
cout<<"Task 8: copy constructor."<<endl;
cout<<"        all elements of the new IntArray object:"<<endl;
cout<<"  ";// 用于对齐
cout<<setw(10)<<" ";
cout<<setw(10)<<"dim2:";
cout<<setw(10)<<"0";
cout<<setw(11)<<"1"; // 输出维度2（列）的编号
cout<<"\n";
cout<<"  ";
cout<<setw(10)<<"dim1"<<endl;
for (int i=0;i<a[0];i=i+1){
	cout<<"  ";
	cout<<setw(10)<<i;
	cout<<setw(10)<<" ";
	for (int j=0;j<a[1];j=j+1){
		cout<<setw(10);
		cout<<IA8_copy(i,j);
		cout<<";";
		}
	cout<<"\n";
	}
cout<<endl;


// Task 9: 3D Array Element Access
dim=3;
a={2,2,2};
IntArray IA9(2,2,2);
for (int i=0;i<a[0];i=i+1){
for (int j=0;j<a[1];j=j+1){
for (int k=0;k<a[2];k=k+1){
IA9.ptr[(i*a[1]+j)*a[2]+k]=100*(i+1)+10*(j+1)+k+1;
}
}
}
cout<<"Task 9: 3D array element access."<<endl;
cout<<"        all elements of the IntArray object:"<<endl;
for (int k=0;k<a[2];k=k+1){
cout<<"        dim3="<<k<<endl;
cout<<"  ";// 用于对齐
cout<<setw(10)<<" ";
cout<<setw(10)<<"dim2:";
cout<<setw(10)<<"0";
cout<<setw(11)<<"1"; // 输出维度2（列）的编号
cout<<"\n";
cout<<"  ";
cout<<setw(10)<<"dim1"<<endl;
for (int i=0;i<a[0];i=i+1){
	cout<<"  ";
	cout<<setw(10)<<i;
	cout<<setw(10)<<" ";
	for (int j=0;j<a[1];j=j+1){
		cout<<setw(10);
		cout<<IA9(i,j,k);
		cout<<";";
		}
	cout<<"\n";
	}
cout<<endl;
}


// Task 10: 4D Array Operations
dim=4;
a={2,2,2,2};
IntArray IA10(2,2,2,2);
int value=0;
int index=0;
for (int i=0;i<a[0];i=i+1){
for (int j=0;j<a[1];j=j+1){
for (int k=0;k<a[2];k=k+1){
for (int l=0;l<a[3];l=l+1){
value=1000*(i+1)+100*(j+1)+10*(k+1)+l+1;
index=( ( i*a[1] + j )*a[2] + k )*a[3] + l;
IA10.ptr[index]=value;
}
}
}
}
cout<<"Task 10: 4D array operations."<<endl;
cout<<"        all elements of the IntArray object after the assignment:"<<endl;
for (int l=0;l<a[3];l=l+1){
for (int k=0;k<a[2];k=k+1){
cout<<"        dim3="<<k<<", dim4="<<l<<endl;
cout<<"  ";// 用于对齐
cout<<setw(10)<<" ";
cout<<setw(10)<<"dim2:";
cout<<setw(10)<<"0";
cout<<setw(11)<<"1"; // 输出维度2（列）的编号
cout<<"\n";
cout<<"  ";
cout<<setw(10)<<"dim1"<<endl;
for (int i=0;i<a[0];i=i+1){
	cout<<"  ";
	cout<<setw(10)<<i;
	cout<<setw(10)<<" ";
	for (int j=0;j<a[1];j=j+1){
		cout<<setw(10);
		cout<<IA10(i,j,k,l);
		cout<<";";
		}
	cout<<"\n";
	}
cout<<endl;
}
}
IA10.zero_out();
cout<<"        ------------------------------------"<<endl; // 分割线
cout<<"        all elements of the IntArray object after calling zero_out() method:"<<endl;
for (int l=0;l<a[3];l=l+1){
for (int k=0;k<a[2];k=k+1){
cout<<"        dim3="<<k<<", dim4="<<l<<endl;
cout<<"  ";// 用于对齐
cout<<setw(10)<<" ";
cout<<setw(10)<<"dim2:";
cout<<setw(10)<<"0";
cout<<setw(11)<<"1"; // 输出维度2（列）的编号
cout<<"\n";
cout<<"  ";
cout<<setw(10)<<"dim1"<<endl;
for (int i=0;i<a[0];i=i+1){
	cout<<"  ";
	cout<<setw(10)<<i;
	cout<<setw(10)<<" ";
	for (int j=0;j<a[1];j=j+1){
		cout<<setw(10);
		cout<<IA10(i,j,k,l);
		cout<<";";
		}
	cout<<"\n";
	}
cout<<endl;
}
}

return 0;
}

