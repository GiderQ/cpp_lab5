#include <iostream>
#include <syncstream>
#include <chrono>
#include <future>

using namespace std;

const int quickCalc = 1;
const int slowCalc = 7;

void compute(const string& name, int typeCalc) {
	this_thread::sleep_for(chrono::seconds(typeCalc));
	osyncstream(cout) << name << endl;
}

void slow(const string& name) {
	compute(name, slowCalc);
}

void fast(const string& name) {
	compute(name, quickCalc);
}

void work() {
    auto start = chrono::steady_clock::now();

    promise<void> pA2, pB2, pC;
    future<void> fA2 = pA2.get_future();
    future<void> fB2 = pB2.get_future();
    future<void> fC = pC.get_future();

    auto fA = async(launch::async, [&]() {
        fast("A1");
        fast("A2");
        pA2.set_value();

        fB2.wait();
        fast("D");
        });

    auto fB = async(launch::async, [&]() {
        slow("B1");
        fast("B2");
        pB2.set_value();
        });

    auto fCthread = async(launch::async, [&]() {
        slow("C");
        pC.set_value();
        fast("F");
        });

    fA.wait();
    fB.wait();
    fCthread.wait();

    osyncstream(cout) << "Work is done!" << endl;

    auto end = chrono::steady_clock::now();

    auto duration = chrono::duration<double>(end - start);
    cout << "\nFunction time: " << duration.count() << " sec. \n";
}

int main() {
	work();
}