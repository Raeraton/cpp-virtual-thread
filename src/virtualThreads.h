#ifndef VIRTUAL_THREADS_H
#define VIRTUAL_THREADS_H

#include <vector>
#include <functional>
#include <thread>
#include <string>
#include <mutex>


namespace v_threads {

    class VirtualThreadList{
    public:
        VirtualThreadList(const VirtualThreadList& other) = delete;
        VirtualThreadList& operator=(const VirtualThreadList& other) = delete;
        VirtualThreadList( VirtualThreadList&& other ) = delete;
        VirtualThreadList& operator=( VirtualThreadList&& other ) = delete;


        VirtualThreadList( unsigned workers_count=4, unsigned time_to_sleep_ns=10 );
        ~VirtualThreadList();

        void add( const std::string& name, std::function<void(void**)> func, void** args=nullptr );
        

        /// @brief dont use the class after calling this
        void joinAll();

        struct _Signal{
            std::string name;
            std::function<void(void**)> func;
            void* args;
        };
    
    private:
        unsigned m_time_to_sleep;

        std::vector<std::thread*> m_workers;

        std::vector<_Signal> m_signals;
        std::mutex m_signals_mutex;

        bool m_running;

        void _worker_func( std::string worker_name );
    
    };

}


#endif