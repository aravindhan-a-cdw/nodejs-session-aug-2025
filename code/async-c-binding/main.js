const addon = require("./build/Release/addon.node");

const number = 10;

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
      resolve(result);
    });
  });
}

async function main() {
  console.log("Starting the heavy task...");
  calcFibonacci(number).then((result) => {
    console.log(`Fibonacci(${number}) = ${result}`);
    console.log("Heavy task is done! Main thread was not blocked.");
  });

  console.log("Main thread is not blocked and can do other things.");
  for (let i = 0; i < 20; i++) {
    console.log(i);
  }
  console.log("Main thread is done with other tasks.");
}

main();
