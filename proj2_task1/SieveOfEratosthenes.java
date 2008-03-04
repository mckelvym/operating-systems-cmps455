// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 2 - Task 1 - Primes & Fibonacci
// March 5, 2008

class SieveOfEratosthenes implements Runnable
{
	private int upper_limit; // generate primes up to this number
	private boolean list[]; // list of found primes

	public SieveOfEratosthenes(String ul)
	{
		int lim = Integer.parseInt(ul) + 1;
		if (lim < 2)
			throw new IllegalArgumentException();

		this.upper_limit = lim;
		this.list = new boolean[upper_limit];
	}

	public void run()
	{
		int i;
		list[2] = list[3] = true; // these are primes
		for(i = 4; i < upper_limit; i++) // knock out a lot of non-primes
			list[i] = (i%2 == 0 || i%3 == 0)? false : true;
		for(i = 3; i < upper_limit; i += 2){
			if(list[i]){ // if we think it is prime
				list[i] = is_prime(i); // is it really?
				// cross out multiples of this number
				for(int j = 0; (i*i + j*i) < upper_limit; j++){
					list[i*i + j*i] = false;
				}
			}
		}
	}

	private boolean is_prime(int value) // determine if a number is prime
	{
		if(value <= 2)
			return (value == 2);
		else if(value%2 == 0)
			return false;
		// look only up to the square root
		for(int i = 3; i <= Math.ceil(Math.sqrt(value)); i += 2){
			if(value%i == 0)
				return false;
		}
		return true;
	}

	public boolean[] get_list()
	{
		return list;
	}

	public void print_list() // print out the list of primes
	{
		int printed = 0;
		for(int i = 2; i < upper_limit; i++){
			if(list[i]){
				if(printed%10 == 0)
					System.out.println();
				System.out.print(((printed%10==0)? "" : "\t") + i);
				printed++;
			}
		}
		System.out.println();
	}
}
