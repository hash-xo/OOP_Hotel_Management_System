

package oop_project;

import javax.swing.*;
import java.awt.*;
import java.awt.event.*;
import java.util.ArrayList;

class Person {
    private String name;

    public Person(String name) { 
        this.name = name; 
    }
    
    public String getName() { return name; }
    public void setName(String name) { this.name = name; }
    
    public String toString() { 
        return "Name: " + name; 
    }
}

class Customer extends Person {
    private String cnic;
    private String location;
    private String paymentMethod;
    private int roomNumber;

    public Customer(String name, String cnic, String location, String paymentMethod, int roomNumber) {
        super(name);
        this.cnic = cnic;
        this.location = location;
        this.paymentMethod = paymentMethod;
        this.roomNumber = roomNumber;
    }

    public String getCnic() { return cnic; }
    public String getLocation() { return location; }
    public String getPaymentMethod() { return paymentMethod; }
    public int getRoomNumber() { return roomNumber; }

    public String toDetailedString() {
        return "Name: " + getName() + 
               "\nCNIC: " + cnic + 
               "\nLocation: " + location +
               "\nPayment Method: " + paymentMethod + 
               "\nRoom Number: " + roomNumber + 
               "\n------------------\n";
    }
}

class Staff extends Person {
    private String position;

    public Staff(String name, String position) {
        super(name);
        this.position = position;
    }

    public String toString() {
        return super.toString() + " - Position: " + position;
    }
}

class Room {
    private int roomNumber;
    private boolean isBooked;

    public Room(int roomNumber) {
        this.roomNumber = roomNumber;
        this.isBooked = false;
    }

    public boolean isAvailable() { return !isBooked; }
    public void book() { isBooked = true; }
    public void checkout() { isBooked = false; }
    public int getRoomNumber() { return roomNumber; }

    public String toString() {
        String status = "";
        if (isBooked) {
            status = "Booked";
        } else {
            status = "Available";
        }
        return "Room " + roomNumber + " - " + status;
    }
}


class Hotel {
    private ArrayList<Room> rooms = new ArrayList<>();
    private ArrayList<Customer> customers = new ArrayList<>();
    private ArrayList<Staff> staffList = new ArrayList<>();
    private int customersToday = 0;

    public Hotel(int totalRooms) {
      
        for (int i = 1; i <= totalRooms; i++) {
            rooms.add(new Room(i));
        }
  
        addStaff("Ali", "Manager");
        addStaff("Sara", "Receptionist");
        addStaff("John", "Cleaner");
    }

    public void addStaff(String name, String position) {
        staffList.add(new Staff(name, position));
    }

    public String showAllRooms() {
        String result = "";
        for (int i = 0; i < rooms.size(); i++) {
            result += rooms.get(i).toString() + "\n";
        }
        return result;
    }

    public String showAvailableRooms() {
        String result = "";
        for (int i = 0; i < rooms.size(); i++) {
            if (rooms.get(i).isAvailable()) {
                result += rooms.get(i).toString() + "\n";
            }
        }
        return result;
    }

    public String showCurrentCustomers() {
        if (customers.size() == 0) {
            return "No customers currently checked in.";
        }
        
        String result = "";
        for (int i = 0; i < customers.size(); i++) {
            Customer c = customers.get(i);
            result += "Customer " + (i + 1) + ":\n";
            result += c.toDetailedString();
        }
        return result;
    }

    public String showStaff() {
        String result = "";
        for (int i = 0; i < staffList.size(); i++) {
            result += staffList.get(i).toString() + "\n";
        }
        return result;
    }

    public String showDailyReport() {
        int availableRooms = 0;
        int occupiedRooms = 0;
        
        for (int i = 0; i < rooms.size(); i++) {
            if (rooms.get(i).isAvailable()) {
                availableRooms++;
            } else {
                occupiedRooms++;
            }
        }
        
        return "--- Daily Report ---\n" +
               "Total Customers Today: " + customersToday + "\n" +
               "Total Staff: " + staffList.size() + "\n" +
               "Total Rooms: " + rooms.size() + "\n" +
               "Available Rooms: " + availableRooms + "\n" +
               "Occupied Rooms: " + occupiedRooms;
    }

    public String bookRoom(String name, String cnic, String location, String paymentMethod) {
        for (int i = 0; i < rooms.size(); i++) {
            Room room = rooms.get(i);
            if (room.isAvailable()) {
                room.book();
                customers.add(new Customer(name, cnic, location, paymentMethod, room.getRoomNumber()));
                customersToday++;
                return "Room " + room.getRoomNumber() + " successfully booked for " + name + ".";
            }
        }
        return "No rooms available.";
    }

    public String checkoutCustomer(String name) {
        for (int i = 0; i < customers.size(); i++) {
            Customer c = customers.get(i);
            if (c.getName().equalsIgnoreCase(name)) {
                rooms.get(c.getRoomNumber() - 1).checkout();
                customers.remove(i);
                return name + " has successfully checked out.";
            }
        }
        return "Customer not found.";
    }
}

public class OOP_Project {
    
    private static Hotel hotel = new Hotel(10); 
    public static void main(String[] args) {
        JFrame mainFrame = new JFrame("Hotel Management System - Main Menu");
        mainFrame.setSize(400, 300);
        mainFrame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        mainFrame.setLocationRelativeTo(null);

        JPanel panel = new JPanel(new GridLayout(3, 1, 10, 10));
        panel.setBorder(BorderFactory.createEmptyBorder(20, 20, 20, 20));
        
        JButton customerBtn = new JButton("Customer Portal");
        JButton staffBtn = new JButton("Staff Portal");
        JButton exitBtn = new JButton("Exit System");

        panel.add(customerBtn);
        panel.add(staffBtn);
        panel.add(exitBtn);
        mainFrame.add(panel);
        mainFrame.setVisible(true);

        customerBtn.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                showCustomerInterface();
            }
        });
        
        staffBtn.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                showStaffInterface();
            }
        });
        
        exitBtn.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                System.exit(0);
            }
        });
    }

    private static void showCustomerInterface() {
        JFrame customerFrame = new JFrame("Customer Interface");
        customerFrame.setSize(400, 300);
        customerFrame.setLocationRelativeTo(null);
        customerFrame.setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);

        JPanel panel = new JPanel(new GridLayout(3, 1, 10, 10));
        panel.setBorder(BorderFactory.createEmptyBorder(20, 20, 20, 20));
        
        JButton bookBtn = new JButton("Book a Room");
        JButton checkoutBtn = new JButton("Customer Checkout");
        JButton backBtn = new JButton("Back to Main Menu");

        panel.add(bookBtn);
        panel.add(checkoutBtn);
        panel.add(backBtn);

        customerFrame.add(panel);
        customerFrame.setVisible(true);

        bookBtn.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                bookRoomDialog();
            }
        });
        
        checkoutBtn.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                checkoutDialog();
            }
        });
        
        backBtn.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                customerFrame.dispose();
            }
        });
    }

    private static void showStaffInterface() {
        JFrame staffFrame = new JFrame("Staff Interface");
        staffFrame.setSize(400, 500);
        staffFrame.setLocationRelativeTo(null);
        staffFrame.setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE);

        JPanel panel = new JPanel(new GridLayout(7, 1, 5, 5));
        panel.setBorder(BorderFactory.createEmptyBorder(10, 20, 10, 20));
        
        JButton showStaffBtn = new JButton("Show Staff List");
        JButton showCustomersBtn = new JButton("Show Current Customers");
        JButton roomStatusBtn = new JButton("Check Room Status");
        JButton reportBtn = new JButton("View Daily Report");
        JButton bookRoomBtn = new JButton("Book a Room");
        JButton checkoutBtn = new JButton("Customer Checkout");
        JButton backBtn = new JButton("Back to Main Menu");

        panel.add(showStaffBtn);
        panel.add(showCustomersBtn);
        panel.add(roomStatusBtn);
        panel.add(reportBtn);
        panel.add(bookRoomBtn);
        panel.add(checkoutBtn);
        panel.add(backBtn);

        staffFrame.add(panel);
        staffFrame.setVisible(true);

        showStaffBtn.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                showTextDialog("Staff List", hotel.showStaff());
            }
        });
        
        showCustomersBtn.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                showTextDialog("Customers", hotel.showCurrentCustomers());
            }
        });
        
        roomStatusBtn.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                showTextDialog("Rooms", hotel.showAllRooms());
            }
        });
        
        reportBtn.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                showTextDialog("Daily Report", hotel.showDailyReport());
            }
        });
        
        bookRoomBtn.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                bookRoomDialog();
            }
        });
        
        checkoutBtn.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                checkoutDialog();
            }
        });
        
        backBtn.addActionListener(new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                staffFrame.dispose();
            }
        });
    }

    private static void showTextDialog(String title, String content) {
        JTextArea area = new JTextArea(content);
        area.setEditable(false);
        JScrollPane scroll = new JScrollPane(area);
        scroll.setPreferredSize(new Dimension(300, 200));
        JOptionPane.showMessageDialog(null, scroll, title, JOptionPane.INFORMATION_MESSAGE);
    }

    private static void bookRoomDialog() {
        JTextField nameField = new JTextField();
        JTextField cnicField = new JTextField();
        JTextField locField = new JTextField();
        JTextField payField = new JTextField();

        Object[] message = {
            "Full Name:", nameField,
            "CNIC:", cnicField,
            "Location/City:", locField,
            "Payment Method:", payField
        };

        int option = JOptionPane.showConfirmDialog(null, message, "Book a Room", JOptionPane.OK_CANCEL_OPTION);
        if (option == JOptionPane.OK_OPTION) {
            if(nameField.getText().isEmpty() || cnicField.getText().isEmpty()) {
                JOptionPane.showMessageDialog(null, "Name and CNIC are required!");
                return;
            }
            
            String result = hotel.bookRoom(nameField.getText(), cnicField.getText(), locField.getText(), payField.getText());
            JOptionPane.showMessageDialog(null, result);
        }
    }

    private static void checkoutDialog() {
        String name = JOptionPane.showInputDialog(null, "Enter Customer Name for Checkout:");
        if (name != null && !name.trim().isEmpty()) {
            String result = hotel.checkoutCustomer(name.trim());
            JOptionPane.showMessageDialog(null, result);
        }
    }
}