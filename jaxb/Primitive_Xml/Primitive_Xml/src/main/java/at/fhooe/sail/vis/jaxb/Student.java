package at.fhooe.sail.vis.jaxb;

import jakarta.xml.bind.annotation.XmlRootElement;

@XmlRootElement
@XmlAccessorType(XmlAccessType.FIELD)
public class Student {
    public class Student{
        @XmlElement(name="first_name")
        String firstname;
        @XmlElement(name="first_name")
        String lastname;
        int age;
        public Student(){}
        public Student(final String firstname, final String lastname, final int age){
            this.firstname = firstname;
            this.lastname = lastname;
            this.age = age;
        }
    }
}