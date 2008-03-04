// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 2 - Task 1 - Primes & Fibonacci
// March 5, 2008

public class Fibonacci
{
	public static void main(String[] args)
	{
		if(args.length != 1){
			System.err.println("Usage Fibonacci <integer>");
			System.exit(0);
		}

		// create a new fibonacci generator
		FibonacciGenerator fib_gen = new FibonacciGenerator(args[0]);
		Thread worker = new Thread(fib_gen); // create a new thread
		long list[];

		worker.start(); // start the thread
		try{
			worker.join(); // block the thread until it terminates
		}
		catch(InterruptedException e){}

// 		fib_gen.print_list(); // print the list of fibonacci numbers

		list = fib_gen.get_list();
		Fibonacci.print_list(list);
	}

	public static void print_list(long list[])
	{
		for(int i = 0; i < list.length; i++){
			System.out.print(((i==0)? "" : ", ") + list[i]);
		}
		System.out.println();
	}
}


