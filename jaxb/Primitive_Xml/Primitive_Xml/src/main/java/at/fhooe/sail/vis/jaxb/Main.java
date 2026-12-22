package at.fhooe.sail.vis.jaxb;

public class Main {
	public static void main(String[] args) throws JAXBException{

        System.out.println("JAXB Conversion to XML");

        Student s = new Student("jane", "doe", 43);
        JAXBContext context = JAXBContext.newInstance(new Class[]{Student.class});
        Marshaller marshaller = context.createMarshaller();

        // marshaller.setProperty(Marshaller.JAXB_FORMATTED_OUTPUT, true);

        StringWriter sw = new StringWriter();
        marshaller.marshal(s, sw);
        System.out.println("Student serialized: " + sw.toString());
	}
}
