#include <iostream>
#include <memory>
#define interface struct

// This code defines a set of mathematical operation interfaces and a concrete implementation called AliceMatic.
// It also includes a template class IEasyTufNess to manage shared pointers to these interfaces.
// The main function demonstrates the usage of AliceMatic through IEasyTufNess.
// Each interface defines pure virtual functions for various operations, and AliceMatic provides concrete implementations for these operations.
// The code uses C++14 features such as auto return types and template member functions.
// Note: The code uses the 'interface' keyword as a macro for 'struct' to define interfaces.
// The code also includes some comments in Japanese, which are not translated here.
// The code is structured to allow easy extension and modification of mathematical operations.
///
//by AliceWonderland
//2024.06.20
//MIT License
//but not trow compiler errors.

using namespace std;
interface I {
	virtual void f() = 0;
};

interface INot: public I{
	template<class R,class Arg>
	virtual R NotVT(const Arg& a) = 0; // Pure virtual function
	template<class R, class Arg>
	R NotT(Arg& a) { return NotVT<R,Arg>(a); }
	auto Not(const auto& a) { return NotT<auto,auto>(a); }
	virtual auto operator!() { return Not(0); }// This function is not pure virtual
};

interface IPlus : public I{
	template<class R,class Arg>
	virtual R PlusVT(const Arg& a, const Arg& b) = 0; // Pure virtual function
	template<class R, class Arg>
	R PlusT(Arg& a, Arg& b) { return PlusVT(a,b); }
	auto Plus(const auto& a, const auto& b) { return PlusT<auto,auto>(a,b); }
	const auto Plus(const auto& a, const auto& b) const { return PlusT<auto,auto>(a,b); }
	auto Add(auto a, auto b) { return a+b; }
	auto operator()(const auto& a, const auto& b) { return a + b; }
	auto operator+(const auto& a, const auto& b) const { return Plus(a, b); }
};


interface IPlusE : public IPlus,INot{};

interface ICut : public I{
	void f() override { cout << "ICut::f()" << endl; }
	template<class R,class Arg>
	virtual R CutVT(Arg a, Arg b) = 0; // Pure virtual function
	template<class R,class Arg>
	R CutT(Arg a,Arg b) { return CutVT<R,Arg>(a,b); }
	auto Cut(const auto& a, const auto& b) { return CutT<auto,auto>(a,b); }
	const auto Cut(const auto& a, const auto& b)  const { return CutT<auto,auto>(a,b); }
	const auto Sub(const auto& a, const auto& b) { return a - b; }
	auto operator()(const auto& a, const auto& b) { return Cut(a, b); }
	auto operator-(const auto& a, const auto& b) const { return Cut(a, b); }
	template<class R, class Arg>
	virtual R NotPlus(Arg a, Arg b) { return Plus(a, b); }// This function is not pure virtual
};
interface ICutE : public ICut, INot{};

interface ITract : public IPlusE, ICut{};

interface IMuluti{
	virtual void f() override { cout << "IMuluti::f()" << endl; }
	template<class R,class Arg>
	virtual R MulutiVT(const Arg& a,const Arg& b) = 0; // Pure virtual function
	template<class R,class Arg>
	R MulutiT(Arg& a, Arg b) { return MultiVT<R,Arg>(a,b); }
	auto Muluti(const auto&& a, const auto& b) { return MultiT<auto,auto>(a,b); }
	auto Mul(const auto& a, const auto& b){ return MultiT<auto,auto>(a,b); }
	const auto Mul(const auto& a, const auto& b) const { return MultiT<auto,auto>(a,b); }
	auto operator()(const auto& a, const auto& b) { return Multi(a, b); }
	auto operator*(const auto& a, const auto& b) const { return Multi(a, b); }
};

interface IMulutiE:public IMuluti,INot{};

interface IPowerE : public IMuluti,INot{};

interface IDivi{
	virtual void f() override { cout << "IDivi::f()" << endl; }
	template<class R,class Arg>
	virtual R DiviVT(const Arg & a, const Arg & b) = 0; // Pure virtual function
	template<class R,class Arg>
	R DiviT(Arg& a, Arg b) { return DiviVT<R, Arg>(a, b); }
	auto Divi(const auto& a, const auto& b) { return DiviT<auto, auto>(a, b); }
	auto Div(const auto& a, const auto& b) { return DiviT<auto, auto>(a, b); }
	const auto Div(const auto& a, const auto& b) const { return DiviT<auto, auto>(a, b); }
	auto operator()(const auto& a, const auto& b) { return Divi(a, b); }
	auto operator/(const auto& a, const auto& b) const { return Divi(a, b); }
};
interface IDiviE : public IDivi, INot{};

interface IModulo
{
	virtual void f() override { cout << "IModulo::f()" << endl; }
	template<class R,class Arg>
	virtual R ModuloVT(const Arg& a, const Arg& b) = 0; // Pure virtual function
	template<class R,class Arg>
	R ModuloT(Arg& a, Arg b) { return ModuloVT<R, Arg>(a, b); }
	auto Modulo(const auto& a, const auto& b) { return ModuloT<auto, auto>(a, b); }
	auto Mod(const auto& a, const auto& b) { return ModuloT<auto, auto>(a, b); }
	const auto Mod(const auto& a, const auto& b) const { return ModuloT<auto, auto>(a, b); }
	auto operator()(const auto& a, const auto& b) { return Modulo(a, b); }
	auto operator%(const auto& a, const auto& b) const { return Modulo(a, b); }
};

interface IModuloE:public IModulo,INot{};
interface IDivition:public IDiviE,IModuloE{};

interface IAliceMatic:public IPlusE,ICutE,IPowerE,IDivition{};

struct AliceMatic:public IAliceMatic{
	void f() override { cout << "AliceMatic::f()" << endl; }
	template<class R,class Arg>
	R PlusVT(const Arg& a, const Arg& b) override { return a + b; }
	template<class R,class Arg>
	R CutVT(Arg a, Arg b) override { return a - b; }
	template<class R,class Arg>
	R MultiVT(const Arg& a, const Arg& b) override { return a * b; }
	template<class R,class Arg>
	R DiviVT(const Arg& a, const Arg& b) override { return a / b; }
	template<class R, class Arg>
	R ModuloVT(const Arg& a, const Arg& b) override { return a % b; }
	template<class R, class Arg>
	R NotVT(const Arg& a) override { return !a; }
};

template<class T>
interface IEasyTufNess
{
	T* operator->() { return pAliceMatic.get(); }
	IEasyTufNess() : pAliceMatic(make_shared<T>()) {}
	IEasyTufNess(const IEasyTufNess& rhs) : pAliceMatic(rhs.pAliceMatic) {}
	T* get() { return pAliceMatic.get(); }
	std::shared_ptr<T> get_sp() { return pAliceMatic; }
	template<class Y> std::shared_ptr<Y> get_sp_as() { return pAliceMatic; }
	template<class Y> IEasyTufNess<Y> get_tuf_as() { IEasyTufNess<Y> E(*this); return E; }
	
private:
	std::shared_ptr<IAliceMatic> pAliceMatic;
};

int main() {
	IEasyTufNess<AliceMatic> alice;
	alice->f();
	cout << "Plus(1,2)=" << alice->Plus(1, 2) << endl;
	cout << "Cut(5,3)=" << alice->Cut(5, 3) << endl;
	cout << "Mul(4,6)=" << alice->Mul(4, 6) << endl;
	cout << "Div(8,2)=" << alice->Div(8, 2) << endl;
	cout << "Mod(7,3)=" << alice->Mod(7, 3) << endl;
	cout << "Not(0)=" << alice.get_tuf_as<IPlus>.get_tuf_as<INot>->Not(0)<< endl;
	cout << "Not(1)=" << alice.get_tuf_as<IPlus>.get_tuf_as<INot>->Not(1)<< endl;
	return 0;
}

