// Mark McKelvy (jmm0468)
// CMPS455: Operating Systems
// Project 2 - Task 1 - Primes & Fibonacci
// March 5, 2008

import java.util.Hashtable;

class HashedSieveOfEratosthenes implements Runnable
{
	private long upper_limit;
	private Hashtable list;

	public HashedSieveOfEratosthenes(String ul)
	{
		long lim = Long.parseLong(ul) + 1;
		if (lim < 2)
			throw new IllegalArgumentException();

		this.upper_limit = lim;
		this.list = new Hashtable();
	}

	public void run()
	{
		long i;
		Object o;
		list.put(new Long(2), true);
		list.put(new Long(3), true);
		for(i = 4; i < upper_limit; i++){
			list.put(new Long(i), (i%2 == 0 || i%3 == 0)? false : true);
		}
		for(i = 3; i < upper_limit; i += 2){
			//			o = list.get(i);
			if(((Boolean)(list.get(new Long(i)))).booleanValue()){
				list.put(new Long(i), is_prime(i));
				for(int j = 0; (i*i + j*i) < upper_limit; j++){
					list.put(new Long(i*i + j*i), false);
				}
			}
		}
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

	public Hashtable get_list()
	{
		return list;
	}

	public void print_list()
	{
 		long printed = 0;
		for(long i = 2; i < upper_limit; i++){
			if(((Boolean)(list.get(new Long(i)))).booleanValue()){
				if(printed%10 == 0)
					System.out.println();
				System.out.print(((printed%10==0)? "" : "\t") + i);
				printed++;
			}
		}
		System.out.println();
	}
}
