// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 2 - Task 1 - Primes & Fibonacci
// March 5, 2008

public class Primes
{
	public static void main(String[] args)
	{
		if(args.length != 1){
			System.err.println("Usage Primes <integer>");
			System.exit(0);
		}

		// create a new sieve
		SieveOfEratosthenes sieve = new SieveOfEratosthenes(args[0]);
		Thread worker = new Thread(sieve); // create a new thread

		worker.start(); // start the thread
		try{
			worker.join(); // block the thread until it terminates
		}
		catch(InterruptedException e){}

		sieve.print_list(); // print the list of primes
	}
}


