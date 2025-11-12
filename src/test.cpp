#include "virtualThreads.h"

#include <iostream>
#include <string>
#include <chrono>

#define NUM_TYPE __uint128_t


//
NUM_TYPE test_func( NUM_TYPE n ){
    if( n < 2 )
        return 1;

    return test_func(n-1) + test_func(n-2);
}

std::string uint128_to_string(NUM_TYPE value) {
    if (value == 0) return "0";
    std::string result;
    while (value > 0) {
        result = char('0' + (value % 10)) + result;
        value /= 10;
    }
    return result;
}



double test_linear( int ct ){
    auto time_when_started = std::chrono::high_resolution_clock::now();

    for( int i=1;  i<=ct+1; ++i ){

        std::string result = uint128_to_string( test_func(i) );
        std::cout << "fib(" << i << ") = " << result << "\n";
        
    }

    return std::chrono::duration<double>( std::chrono::high_resolution_clock::now() - time_when_started ).count();
}

double test_virtual_threads( int ct, int tc ){
    auto time_when_started = std::chrono::high_resolution_clock::now();

    v_threads::VirtualThreadList vtl( tc, 100 );

    for( int i=1;  i<=ct+1; ++i ){

        vtl.add( 
            "fib_"+std::to_string(i),
            [i](void**){
                std::string result = uint128_to_string( test_func(i) );
                std::cout << "fib(" << i << ") = " << result << '\n';
            },
            nullptr
        );

    }

    vtl.joinAll();

    return std::chrono::duration<double>( std::chrono::high_resolution_clock::now() - time_when_started ).count();
}


int main(){

    double linear_time = test_linear( 45 );
    double vt_time_4 = test_virtual_threads( 45, 4 );
    double vt_time_8 = test_virtual_threads( 45, 8 );
    double vt_time_16 = test_virtual_threads( 45, 16 );
    double vt_time_32 = test_virtual_threads( 45, 32 );

    std::cout << "Linear time: " << linear_time << "s" << std::endl;
    std::cout << "Virtual threads time (4 threads): " << vt_time_4 << "s" << std::endl;
    std::cout << "Virtual threads time (8 threads): " << vt_time_8  << "s" << std::endl;
    std::cout << "Virtual threads time (16 threads): " << vt_time_16  << "s" << std::endl;
    std::cout << "Virtual threads time (32 threads): " << vt_time_32  << "s" << std::endl;

    return 0;

}