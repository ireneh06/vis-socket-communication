package at.fhooe.sail.vis.rmi;

import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;

public class Primitive_RmiClient {
	
    public static void main(String[] _argv) {
		System.out.println("Starting Primitive_RmiClient ... ");
        try {
            Registry reg = LocateRegistry.getRegistry(Registry.REGISTRY_PORT);
            Primitive_RmiInterface rmiInterface =
                    (Primitive_RmiInterface) reg.lookup(Primitive_RmiInterface.KEY);
            String val = rmiInterface.requestData();
            System.out.println("Value is " + val);

        } catch (Exception e) {
            e.printStackTrace();
        }
    }
	
}
