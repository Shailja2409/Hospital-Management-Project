#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient
{
    char name[50];
    int age;
    int id;
    int amount;
};

struct user
{
    char username[50];
    int userpassword;
};

struct Admin
{
    char adminname[50];
    int adpassword;
};

struct appointment
{
    char doctor[50];
    int patientid,time,doctime_slot;
    char day[30];
};


int Register_patient()
{
    FILE *fp;

    struct user u;

    fp = fopen("User.txt","a");

    printf("Enter User Name:");
    scanf("%s",&u.username);

    printf("Enter Password:");
    scanf("%d",&u.userpassword);

    fprintf(fp,"%s\n", u.username);
    fprintf(fp,"%d\n", u.userpassword);

    printf("Registered Successfully!\n");

    fclose(fp);
    return 0;
}

int Login_patient()
{
    FILE *fp;

    struct user u;

    fp = fopen("User.txt","r");

    char user[30];
    int password;

    printf("Enter User Name:");
    scanf("%s", user);

    printf("Enter User Password:");
    scanf("%d",&password);
    
    
    if(strcmp(user, u.username)==0 && (password == u.userpassword)){
        return 1;
    }
}

int Login_admin()
{
    char admin[30];
    int adminpass;

    printf("Enter Admin Name:");
    scanf("%s", admin);

    printf("Enter Admin Password:");
    scanf("%d",&adminpass);

    if(strcmp(admin,"Admin")==0 && (adminpass == 123)){
        return 1;
    }
    else{
        return 0;
    }
}

    /*---Admin Details---*/

void Add_patient()      //Add New Patient
{     
    FILE *fp;
    struct Patient p;

    fp = fopen("patients.txt","a");

    printf("Enter patients Name ID Age:");
    scanf("%s %d %d", p.name, &p.id, &p.age);

    fprintf(fp,"%s %d %d\n", p.name, p.id, p.age);
    fclose(fp);

    printf("Patient is Added!\n");
}

void View_patient()     //View Patient Details
{        
    FILE *fp;
    struct Patient p;

    fp = fopen("patients.txt","r");

    printf("\n----View Patients----\n");

    while(fscanf(fp,"%s %d %d\n", p.name, &p.id, &p.age) != EOF){
        printf("Name:%s ID:%d Age:%d\n", p.name,p.id,p.age);
    }

    fclose(fp);
}

    /*---Room Details---*/

void Allocate_room()        //To Allocate Room
{       
    FILE *fp;

    fp = fopen("Room.txt","a");

    int id,room;

    printf("Enter Patient ID:");
    scanf("%d",&id);

    printf("Enter Room Number:");
    scanf("%d",&room);

    fprintf(fp, "%d\n",id);
    fprintf(fp, "%d\n",room);

    fclose(fp);

    printf("Room Allocated!");
}

void View_rooms()       //View Rooms Allocated
{      

    int id,room;

    FILE *fp = fopen("Room.txt","r");

    while(fscanf(fp,"%d %d",&id, &room) != EOF){
        printf("Patient ID:%d\n",id);
        printf("Room:%d\n",room);
    }

    fclose(fp);
}

void Billing_Report()
{
    struct Patient p;
    p.amount = 5000;

    FILE *fp = fopen("patients.txt","w");

    fprintf(fp,"Patient ID: %d",p.id);
    fprintf(fp,"Amount: %f",p.amount);
    

    fclose(fp);
}

void View_bill(){
    FILE *fp;
    struct Patient p;
    
    fp = fopen("patients.txt","r");

    printf("-----BILL DETAILS-----");

    while(fscanf(fp,"%d %f\n",&p.id,p.amount) != EOF){
        printf("Patient ID:%d\n Total Amount:%f\n",p.id,p.amount);
    }
}


/*---Patient Details---*/

void Book_appointment()     //To Book appointment
{        
    FILE *fp;
    struct appointment a;
    int time;
    char day[30];
    
    fp = fopen("Appointments.txt","a");
    
    printf("Enter Patient ID:");
    scanf("%d",&a.patientid);
    
    printf("Enter Doctor Name:");
    scanf("%s", a.doctor);
    
    printf("Enter Day of Appointment:");
    scanf("%s", a.day);
    
    printf("Enter Time for Appointment:");
    scanf("%d",&a.time);
    
    fprintf(fp,"%d %s %s %d\n",a.patientid, a.doctor, a.day,a.time);
    
    fclose(fp);
    
    printf("Appointment Booked!\n");
}

int View_appointment()     //View Appointment of doctor
{        
    FILE *fp;
    struct appointment a;
    
    fp = fopen("Appointments.txt","r");
    
    printf("\n----View Appointment----\n");

    while(fscanf(fp,"%d %s %s %d %d",&a.patientid, a.doctor, a.day,&a.time,&a.doctime_slot) != EOF){
        printf("Patient ID:%d\n Doctor Name:%s\n Day of Appointment:%s\n Time for Appointment:%d\n Doctor's Time Slot:%d",a.patientid, a.doctor, a.day,a.time,a.doctime_slot);
    }

    fclose(fp);
}


void Add_doctorschedule()       //Update Doctor Appointment
{      
    FILE *fp;
    struct appointment a;
    int docstime_slot,time;
    char day[30];
    
    fp = fopen("Appointments.txt","a");
    
    printf("Enter patients ID Doctor name:");
    scanf("%d %s",&a.patientid, a.doctor);

    printf("Enter Doctor's Time Slot:");
    scanf("%d",&docstime_slot);

    fprintf(fp,"%d %s %d\n",&a.patientid, a.doctor,&a.doctime_slot);
    fclose(fp);
    
    printf("Appointment Rescheduled!\n");
}


/*For Admin Details*/
void Admin_menu()
{
int choice;

while(1)
{
    printf("\n---Admin Menu---\n");
    printf("1. Add Patient\n");
    printf("2. View Patient\n");  
    printf("3. Update Doctor Schedule\n");
    printf("4. View Appointments\n");
    printf("5. Allocate Room\n");
    printf("6. View Rooms\n");
    printf("7. Billing Report\n");
    printf("8.View Bill\n");
    printf("9. Logout\n");
    
    scanf("%d",&choice);

    switch (choice)
    {
    case 1:
        Add_patient();
        break;
    
    case 2:
        View_patient();
        break;
    
    case 3:
        Add_doctorschedule();
        break;

    case 4:
        View_appointment();
        break;

    case 5:
        Allocate_room();
        break;

    case 6:
        View_rooms();
        break;

    case 7:
        Billing_Report();
        break;

    case 8:
        View_bill();
        break;

    case 9:
        return;

    default:
        printf("Invalid choice!!\n");
        break;
    }
}
}


    /*For Patient Details*/
    void Patient_menu()
{
    int choice;

    while(1)
    {
        printf("\n---Patient Menu---\n");
        printf("1. Book Appointment\n");
        printf("2. View Appointment\n");
        printf("3. Allocate Room\n");
        printf("4. View Rooms\n");
        printf("5. Logout\n");
        
        scanf("%d",&choice);

        switch (choice)
        {
        case 1:
            Book_appointment();
            break;
        
        case 2:
            View_appointment();
            break;

        case 3:
            Allocate_room();
            break;

        case 4:
            View_rooms();
            break;

        case 5:
            return;
        
        default:
            printf("Invalid choice!!\n");
            break;
        }
    }
}


int main()
{
    
    int ch;

    while(1)
    {
        printf("\n---> HOSPITAL MANAGEMENT SYSTEM <---\n");
        printf("1. Login Admin\n");
        printf("2. Login Patient\n");
        printf("3. Register Patient\n");
        printf("4. Exit\n");

        scanf("%d",&ch);

        switch (ch)
        {
        case 1:
            if (Login_admin){
                Admin_menu();
            }
            else{
                printf("Wrong Admin Login\n");
            }
            break;
        
        case 2:
            if (Login_patient){
                Patient_menu();
            }
            else{
                printf("Wrong Login\n");
            }
            break;

        case 3:
            Register_patient();
            break;
            
        case 4:
            exit(0);
            
        default:
            printf("Invalid Choice!\n");
            break;
        }
    }

    return 0;
}