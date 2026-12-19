package at.fhooe.sail.vis.rmi;

import java.rmi.Remote;
import java.rmi.RemoteException;

public interface Primitive_RmiInterface extends Remote {

    String requestData() throws RemoteException;
    public static final String KEY = "PrimitiveRMIServer-KEY";
}