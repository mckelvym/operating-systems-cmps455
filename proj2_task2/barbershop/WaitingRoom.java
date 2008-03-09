package barbershop;
//Mark McKelvy (jmm0468)
//CMPS455: Operating Systems
//Project 2 - Task 2 - Sleeping Barber
//March 12, 2008

import java.util.concurrent.*;

/**
 * Simulation of a barber's waiting room.
 * It has chairs which customers occupy while
 * waiting for the barber to cut their hair.
 * @author mark
 */
public class WaitingRoom{

	/**
	 * The number of customers that have waited.
	 */
	private int m_total_customers = 0;

	/**
	 * The queue of customers (aka chairs).
	 */
	private ConcurrentLinkedQueue m_customers;

	/**
	 * The barber shop this waiting room is associated with.
	 */
	private BarberShop m_barber_shop;

	/**
	 * Create a new waiting room with associated barbershop.
	 */
	public WaitingRoom(BarberShop barber_shop){
		m_barber_shop = barber_shop;
		m_customers = new ConcurrentLinkedQueue();
	}

	/**
	 * Customer attempts to sit in a chair by calling this method.
	 * This method will check if any chairs are available and if so,
	 * will give the customer an open chair, decreasing the amount
	 * of available chairs.
	 * @return CustomerInfo structure representing the number of this
	 * customer if and they are first in line, or null if the customer
	 * was not able to reserve a chair.
	 */
	public synchronized CustomerInfo occupy_chair(Customer customer){
		int list_size = m_customers.size();
		if(list_size < m_barber_shop.m_num_chairs){
			m_customers.add(customer);
			m_total_customers++;
			list_size++;
			status(list_size);

			notify();
			return new CustomerInfo(m_total_customers, list_size == 1);
		}
		return null;
	}

	/**
	 * Barber uses this method to "tell" the customer to come from
	 * the waiting room to barber's chair. This method will increase
	 * the amount of chairs that are available in the waiting room.
	 */
	public synchronized Customer next_customer_please(){
		boolean printed_once = false;
		while(empty()){
			try{
				if(!printed_once){
					BarberShop.announce("Fly on the wall", "The barber is sleeping.");
					printed_once = true;
				}
				wait();
			}
			catch(InterruptedException e){
				e.printStackTrace();
			}
		}
		if(printed_once){
			BarberShop.announce("Barber", "What what? I'm awake now.");
		}
		BarberShop.announce("Customer", "Hello Mr. Barber.");
		return (Customer)m_customers.poll();
	}

	/**
	 * This method is used to determine if the waiting room
	 * is empty or not, by seeing if all of the chairs are not
	 * occupied.
	 * @return True if the waiting room is empty. False if it is not.
	 */
	public synchronized boolean empty(){
		return m_customers.isEmpty();
	}

	/**
	 * Prints the status on how many customers are currently in the
	 * waiting room, waiting for the barber.
	 * @param num_customers The number of customers currently in the room.
	 */
	private void status(int num_customers){
		switch(num_customers){
		case 0:
			BarberShop.announce("Fly on the wall", "There are no customers in the waiting room.");
			break;
		case 1:
			BarberShop.announce("Fly on the wall", "There is 1 customer in the waiting room.");
			break;
		default:
			BarberShop.announce("Fly on the wall", "There are " + num_customers + " customers in the waiting room.");
			break;
		}
	}
}
