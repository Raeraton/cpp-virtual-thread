#include "virtualThreads.h"

#include <iostream>
#include <chrono>

namespace v_threads{

    VirtualThreadList::VirtualThreadList( unsigned workers_count, unsigned time_to_sleep ){
        m_time_to_sleep = time_to_sleep;

        m_running = true;

        m_workers.reserve(workers_count);
        for( unsigned i=0; i<workers_count; ++i ){
            std::thread* th = new std::thread( 
                &VirtualThreadList::_worker_func,
                this,
                "v_thread_"+std::to_string(i)
            );

            m_workers.emplace_back( th );
        }
    }

    VirtualThreadList::~VirtualThreadList(){
        joinAll();

        for( auto& worker : m_workers ){
            delete worker;
        }
    }

    void VirtualThreadList::add( const std::string& name, std::function<void(void**)> func, void** args ){
        m_signals_mutex.lock();
        m_signals.push_back( _Signal{ .name=name, .func=func, .args=args } );
        m_signals_mutex.unlock();
    }
        
    void VirtualThreadList::joinAll(){
        while( true ){
            m_signals_mutex.lock();
            bool empty = m_signals.empty();
            m_signals_mutex.unlock();

            if( empty )
                break;

            std::this_thread::sleep_for(std::chrono::nanoseconds(m_time_to_sleep));
        }

        m_running = false;
        for( auto& worker : m_workers ){
            if( worker->joinable() ){
                worker->join();
            }
        }
        
    }


    void VirtualThreadList::_worker_func( std::string worker_name ){

        while (m_running){
            
            m_signals_mutex.lock();
            
            if( m_signals.empty() ){
                
                m_signals_mutex.unlock();
                
                std::this_thread::sleep_for(std::chrono::nanoseconds(m_time_to_sleep));
                continue;
            }

            _Signal signal = m_signals[m_signals.size() - 1];
            m_signals.pop_back();

            m_signals_mutex.unlock();

            try{
                signal.func( &signal.args );
            }catch( std::exception e ){
                std::cerr << "[ERROR] VirtualThread '" << worker_name << "' caught exception in signal '" << signal.name << "': " << e.what() << std::endl;
            }catch(...){               
                std::cerr << "[ERROR] VirtualThread '" << worker_name << "' caught unknown exception in signal '" << signal.name << std::endl;
            }



        }
        

    }

}