package barbershop;
//Mark McKelvy (jmm0468)
//CMPS455: Operating Systems
//Project 2 - Task 2 - Sleeping Barber
//March 12, 2008

/**
 * This is a customer of The Barber Shop, looking for a haircut.
 * @author mark
 */
public class Customer implements Runnable{

	/**
	 * Description for intercom announcements.
	 */
	private String m_name;

	/**
	 * Nth customer of the day.
	 */
	private int m_customer_number;

	/**
	 * The waiting room associated with The Barber Shop.
	 */
	private WaitingRoom m_room;

	/**
	 * Creates a new customer who will check the waiting room for
	 * available seats.
	 * @param room The waiting room to check for available seats.
	 */
	public Customer(WaitingRoom room){
		m_room = room;
		m_name = "Customer";
		m_customer_number = 0;
	}

	/**
	 * Get the customer's number.
	 * This value needs to be protected by synchronization because
	 * the barber may ask for the customer's number before it
	 * has been set.
	 * @return The number assigned to the customer.
	 */
	public synchronized int get_customer_number(){
		while(m_customer_number == 0){
			try{
				wait();
			}
			catch(InterruptedException e){
				e.printStackTrace();
			}
		}
		return m_customer_number;
	}

	/**
	 * Set the customer's number.
	 * This value needs to be protected by synchronization because
	 * the barber may ask for the customer's number before it
	 * has been set.
	 * @param customer_number The number to assign to the customer.
	 */
	private synchronized void set_customer_number(int customer_number){
		m_customer_number = customer_number;
		notify();
	}

	/**
	 * The customer has received a hair cut when this method is called.
	 */
	public void got_hair_cut(){
		BarberShop.announce(m_name + " " + Integer.toString(m_customer_number), "Thanks Mr. Barber for the cut.");
	}

	/**
	 * Customer attempts to occupy a chair. The customer reports on
	 * the success or failure of trying to acquire a chair.
	 */
	public void run(){
		CustomerInfo customer_info = m_room.occupy_chair(this);

		if(customer_info == null){
			BarberShop.announce(m_name, "Dang, no empty seats, I'm going home.");
		}
		else{
			set_customer_number(customer_info.m_customer_number);
			if(customer_info.m_is_first){
				BarberShop.announce(m_name + " " + Integer.toString(m_customer_number), "Yay! I'm next in line!");
			}
			else{
				BarberShop.announce(m_name + " " + Integer.toString(m_customer_number), "I'm just sitting here waiting my turn.");
			}
		}
	}

}
