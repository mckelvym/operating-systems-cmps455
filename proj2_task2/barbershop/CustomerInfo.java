package barbershop;
//Mark McKelvy (jmm0468)
//CMPS455: Operating Systems
//Project 2 - Task 2 - Sleeping Barber
//March 12, 2008

/**
 * Information about a customer.
 * @author mark
 *
 */
public class CustomerInfo {

	/**
	 * The current customer's number.
	 */
	public int m_customer_number;

	/**
	 * Is the customer first in line.
	 */
	public boolean m_is_first;

	/**
	 * Creates a new CustomerInfo data structure.
	 * @param customer_number The current customer's number.
	 * @param is_first Is the customer first in line.
	 */
	public CustomerInfo(int customer_number, boolean is_first){
		m_customer_number = customer_number;
		m_is_first = is_first;
	}
}
