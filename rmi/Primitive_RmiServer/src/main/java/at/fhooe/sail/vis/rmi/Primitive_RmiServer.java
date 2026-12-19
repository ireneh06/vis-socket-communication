package at.fhooe.sail.vis.rmi;

import java.rmi.RemoteException;
import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;
import java.rmi.server.UnicastRemoteObject;

public class Primitive_RmiServer extends UnicastRemoteObject implements Primitive_RmiInterface {


    protected Primitive_RmiServer() throws RemoteException {
    }


    public String requestData() throws RemoteException{
        return String.valueOf(System.currentTimeMillis());
    }

    public static void main(String[] _argv)
    {
        try{
            Primitive_RmiServer server = new Primitive_RmiServer();
            System.out.println("Starting Primitive_RmiServer ...");
            Registry reg = LocateRegistry.createRegistry(Registry.REGISTRY_PORT);

            reg.rebind(KEY, server);
            System.out.println("Starting Primitive_RmiServer");
        } catch (RemoteException e){
            e.printStackTrace();
            System.err.println("Startup of Primitive Rmi_server failed");
        }
    }


}
