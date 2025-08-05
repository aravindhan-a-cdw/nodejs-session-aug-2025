const addon = require("./build/Release/addon.node");

const number = 9200;

function doFibonacci(n, callback) {
  console.log(`Calculating Fibonacci(${n}) asynchronously...`);
  addon.asyncFibonacci(n, (err, result) => {
    if (err) {
      console.error("An error occurred:", err);
      return;
    }
    console.log(`Fibonacci(${n}) = ${result}`);
    callback();
  });
}

async function calcFibonacci(n) {
  return new Promise((resolve, reject) => {
    addon.asyncFibonacci(n, (err, result) => {
      if (err) {
        console.error("An error occurred:", err);
        reject(err);
        return;
      }
      console.log(`Fibonacci(${n}) = ${result}`);
      resolve();
    });
  });
}

// function calculateFibonacciIteratively(n) {
//   let a = 0,
//     b = 1,
//     next;
//   for (let i = 0; i <= n; ++i) {
//     if (i <= 1) {
//       next = i;
//     } else {
//       next = a + b;
//       a = b;
//       b = next;
//     }
//   }

//   return next;
// }

async function main() {
  //   doFibonacci(number, () => {
  //     console.log("Heavy task is done! Main thread was not blocked.");
  //   });
  performance.mark("start-async");
  await calcFibonacci(number).then(() => {
    console.log("Heavy task is done! Main thread was not blocked.");
  });
  performance.mark("end-async");
  console.log(
    performance.measure("async-fibonacci", "start-async", "end-async")
  );
  console.log("Main thread is waiting");

  performance.mark("start-sync");
  console.log(
    `Calculating Fibonacci(${number}) iteratively:`,
    calculateFibonacciIteratively(number)
  );
  performance.mark("end-sync");
  console.log(performance.measure("sync-fibonacci", "start-sync", "end-sync"));
  console.log("This synchronous calculation will block the main thread.");
}

main();

// console.log("Starting the heavy task...");

// doFibonacci(number, () => {
//   console.log("Heavy task is done! Main thread was not blocked.");
// });

// // This will log immediately, proving the main thread is not blocked.
// console.log("Main thread is free to do other things.");

// // // We can even set a short timer to show the main thread is still active
// // // setTimeout(() => {
// // //   console.log("...and here is proof that the main thread was responsive!");
// // // }, 1000);

// // function calculateFibonacciRecursively(n) {
// //   if (n <= 1) return n;
// //   return (
// //     calculateFibonacciRecursively(n - 1) + calculateFibonacciRecursively(n - 2)
// //   );
// // }
