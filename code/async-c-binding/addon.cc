#include <napi.h>
#include <thread>
#include <chrono>

// The data structure that will be passed between threads
struct MyData
{
    napi_async_work work;
    napi_ref callback;
    int input;
    long int result;
};

// This function runs in the libuv worker thread. NO N-API CALLS HERE.
void ExecuteWork(napi_env env, void *data)
{
    MyData *myData = static_cast<MyData *>(data);

    // printf("C++ started work on input: %d\n", myData->input);

    std::this_thread::sleep_for(std::chrono::milliseconds(1000)); // Simulate some initial delay

    // Simulate a long-running, CPU-intensive task
    auto start = std::chrono::high_resolution_clock::now();

    // Simple Fibonacci calculation
    long long int a = 0, b = 1, next;
    for (long long int i = 0; i <= myData->input; ++i)
    {
        if (i <= 1)
        {
            next = i;
        }
        else
        {
            next = a + b;
            a = b;
            b = next;
        }
    }

    myData->result = next;

    // printf("C++ finished work on input: %d, result: %ld\n", myData->input, myData->result);

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;
    // printf("C++ work finished in %.10f seconds\n", diff.count());
}

// This function runs back on the main JavaScript thread.
void CompleteWork(napi_env env, napi_status status, void *data)
{
    MyData *myData = static_cast<MyData *>(data);

    // Get the JavaScript callback function
    napi_value callback;
    napi_get_reference_value(env, myData->callback, &callback);

    // Prepare the arguments for the JavaScript callback: error (null) and result
    napi_value argv[2];
    napi_get_null(env, &argv[0]);                     // argv[0] = error (null)
    napi_create_int64(env, myData->result, &argv[1]); // argv[1] = result

    // Call the JavaScript callback
    napi_value global;
    napi_get_global(env, &global);
    napi_value result;
    napi_call_function(env, global, callback, 2, argv, &result);

    // Clean up memory
    napi_delete_async_work(env, myData->work);
    napi_delete_reference(env, myData->callback);
    delete myData;
}

// The JavaScript-facing C++ function
napi_value AsyncFibonacci(napi_env env, napi_callback_info info)
{
    size_t argc = 2;
    napi_value argv[2];
    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);

    // Get input (number) and callback (function) from JavaScript
    int input;
    napi_get_value_int32(env, argv[0], &input);
    napi_value callback = argv[1];

    // Create the data structure to pass to the worker thread
    MyData *myData = new MyData();
    myData->input = input;

    // Create a reference to the JS callback to prevent it from being garbage collected
    napi_create_reference(env, callback, 1, &myData->callback);

    // Create the asynchronous work object
    napi_value workName;
    napi_create_string_utf8(env, "async-fibonacci-work", NAPI_AUTO_LENGTH, &workName);
    napi_create_async_work(env, nullptr, workName, ExecuteWork, CompleteWork, myData, &myData->work);

    // Queue the work to be executed in the libuv thread pool
    napi_queue_async_work(env, myData->work);

    // Return to JavaScript immediately. The work is now happening in the background!
    return nullptr;
}

// Module initialization function
napi_value Init(napi_env env, napi_value exports)
{
    napi_value fn;
    napi_create_function(env, nullptr, 0, AsyncFibonacci, nullptr, &fn);
    napi_set_named_property(env, exports, "asyncFibonacci", fn);
    return exports;
}

NAPI_MODULE(NODE_GYP_MODULE_NAME, Init)