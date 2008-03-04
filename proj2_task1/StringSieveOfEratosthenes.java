// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 2 - Task 1 - Primes & Fibonacci
// March 5, 2008

class StringSieveOfEratosthenes implements Runnable
{
	private long upper_limit;
	private long printed = 0;
	private String list;

	public StringSieveOfEratosthenes(String ul)
	{
		long lim = Long.parseLong(ul) + 1;
		if (lim < 2)
			throw new IllegalArgumentException();

		this.upper_limit = lim;
		this.list = new String();
	}

	public void run()
	{
		long i;
		if(upper_limit >= 3){
			add(2);
			add(3);
		}
		else if(upper_limit == 2){
			add(2);
		}
		for(i = 5; i < upper_limit; i += 2){
			if(!(i%3 == 0)){
				if(is_prime(i))
					add(i);
// 				for(int j = 0; (i*i + j*i) < upper_limit; j++){
// 					list[i*i + j*i] = false;
// 				}
			}
		}
	}

	private void add(long value)
	{
		if(printed%10 == 0)
			list += "\n" + Long.toString(value);
		else
			list += "\t" + Long.toString(value);
		printed++;
	}

	private boolean is_prime(long value)
	{
		if(value <= 2)
			return (value == 2);
		else if(value%2 == 0)
			return false;
		for(long i = 3; i <= Math.ceil(Math.sqrt(value)); i += 2){
			if(value%i == 0)
				return false;
		}
		return true;
	}

	public String get_list()
	{
		return list;
	}

	public void print_list()
	{
		System.out.println(list);
	}
}
