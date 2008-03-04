// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 2 - Task 1 - Primes & Fibonacci
// March 5, 2008

class FibonacciGenerator implements Runnable
{
	private int num; // generate this many terms of fibonacci
	private long list[]; // list of fibonacci numbers

	public FibonacciGenerator(String ul)
	{
		num = Integer.parseInt(ul) + 1;
		if (num < 0)
			throw new IllegalArgumentException();

		this.list = new long[num];
	}

	public void run()
	{
		for(int i = 0; i < num; i++) // start generating the fibonacci sequence
			list[i] = fibonacci(i);
	}

	private long fibonacci(long value) // recursive fibonacci definition
	{
		if(value == 0)
			return 0;
		else if(value == 1)
			return 1;

		return fibonacci(value - 1) + fibonacci(value - 2);
	}

	public long[] get_list()
	{
		return list;
	}

	public void print_list() // print the list of fibonacci numbers
	{
		for(int i = 0; i < num; i++){
			System.out.print(((i==0)? "" : ", ") + list[i]);
		}
		System.out.println();
	}
}
