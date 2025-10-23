#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>


/*MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    timer.start(1000);

    connect(ui->dial_1,SIGNAL(valueChanged(int)),this,SLOT(Qin(int)));
    connect(ui->dial_2,SIGNAL(valueChanged(int)),this,SLOT(Qout(int)));
    connect(ui->dial_3,SIGNAL(valueChanged(int)),this,SLOT(QoutA(int)));
    connect(ui->dial_4,SIGNAL(valueChanged(int)),this,SLOT(QoutB(int)));

    connect(ui->spinBox_1,SIGNAL(valueChanged(int)),this,SLOT(dial_max()));
    connect(ui->spinBox_3,SIGNAL(valueChanged(int)),this,SLOT(dial_max()));
    connect(ui->spinBox_6,SIGNAL(valueChanged(int)),this,SLOT(dial_max()));
    connect(ui->spinBox_7,SIGNAL(valueChanged(int)),this,SLOT(dial_max()));

    connect(ui->spinBox_2,SIGNAL(valueChanged(int)),this,SLOT(t_max()));
    connect(ui->spinBox_5,SIGNAL(valueChanged(int)),this,SLOT(t_max()));
    connect(ui->spinBox_4,SIGNAL(valueChanged(int)),this,SLOT(t_max()));
    connect(&timer,SIGNAL(timeout()),this,SLOT(tanklevel()));

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::Qin(int value)
{
    ui->lcdNumber_1->display(value);
}

void MainWindow::Qout(int value)
{
    ui->lcdNumber_2->display(value);
}

void MainWindow::QoutA(int value)
{
    ui->lcdNumber_3->display(value);
}

void MainWindow::QoutB(int value)
{
    ui->lcdNumber_4->display(value);
}

void MainWindow::dial_max()
{
    ui->dial_1->setMaximum(ui->spinBox_1->value());
    ui->dial_2->setMaximum(ui->spinBox_3->value());
    ui->dial_3->setMaximum(ui->spinBox_6->value());
    ui->dial_4->setMaximum(ui->spinBox_7->value());
}

void MainWindow::t_max()
{
    ui->t1->setMaximum(ui->spinBox_2->value());
    ui->t2->setMaximum(ui->spinBox_5->value());
    ui->t3->setMaximum(ui->spinBox_4->value());
}


void MainWindow::tanklevel()
{
    double cap_max = ui->spinBox_2->value();
    double cap_max_A = ui->spinBox_5->value();
    double cap_max_B = ui->spinBox_4->value();

    double dt = 1.0;
    double caud_in = ui->dial_1->value()/3600;
    double caud_out = ui->dial_2->value()/3600;
    double caud_out_A = ui->dial_3->value()/3600;
    double caud_out_B = ui->dial_4->value()/3600;

    //ACTUALIZAR LOS DISPLAY

    ui->lcdNumber_1->display(caud_in);
    ui->lcdNumber_2->display(caud_out);
    ui->lcdNumber_3->display(caud_out_A);
    ui->lcdNumber_4->display(caud_out_B);

    //LLENADO DEL TANQUE

    double nivel_t = ui->t1->value();
    double nivel_t2 = ui->t2->value();
    double nivel_t3 = ui->t3->value();

    bool nivel_t_bajo = (nivel_t <= 0.1*cap_max);
    bool nivel_t2_bajo = (nivel_t2 <= 0.1*cap_max_A);
    bool nivel_t3_bajo = (nivel_t3 <= 0.1*cap_max_B);

    if(nivel_t_bajo)
    {
        ui->dial_2->setEnabled(false); //unicamente false o true
    }
    else
    {
        ui->dial_2->setEnabled(true);
    }

    if(nivel_t2_bajo)
    {
        ui->dial_3->setEnabled(false); //unicamente false o true
    }
    else
    {
        ui->dial_3->setEnabled(true);
    }

    if(nivel_t3_bajo)
    {
        ui->dial_4->setEnabled(false); //unicamente false o true
    }
    else
    {
        ui->dial_4->setEnabled(true);
    }
    
    double simulacion = 100; //para acelerar el proceso de llenado
    nivel_t = nivel_t + (caud_in)*dt*simulacion; //llenado del tanque 1
    
    //tanque 1
    if(nivel_t > cap_max)
    {
        ui->dial_1->setValue(0);
        ui->lcdNumber_1->display(0);
        //ui->spinBox_1->setValue(0);
        ui->dial_1->setEnabled(false);
    }else{
        ui->dial_1->setEnabled(true);
    }

    //tanque 2

    if(nivel_t2 > cap_max_A)
    {
        ui->spinBox_6->setEnabled(false);
        ui->dial_3->setEnabled(false);
    }else{
        ui->spinBox_6->setEnabled(true);
        ui->dial_3->setEnabled(true);
    }

    //tanque 3

    if(nivel_t3 > cap_max_B)
    {
        ui->spinBox_7->setEnabled(false);
        ui->dial_4->setEnabled(false);
    }else{
        ui->spinBox_7->setEnabled(true);
        ui->dial_4->setEnabled(true);
    }
    
    if((nivel_t >0.1*cap_max) && caud_out>0)
    {
        bool tanque_lleno_A = (ui->t2->value() >= cap_max_A);
        bool tanque_lleno_B = (ui->t3->value() >= cap_max_B);
        bool Aprohibido = (ui->checkBox_A->isChecked());
        bool Bprohibido = (ui->checkBox_B->isChecked());
        
        bool A_puede_recibir= !tanque_lleno_A && !Aprohibido;
        bool B_puede_recibir= !tanque_lleno_B && !Bprohibido;
        
        bool salida_bloqueada= ((tanque_lleno_A && tanque_lleno_B)
                            || (tanque_lleno_A  && Bprohibido)
                            || (Aprohibido      && Bprohibido)
                            || (tanque_lleno_B  && Aprohibido));

        if(salida_bloqueada)
        {
            ui->dial_2->setValue(0);
            ui->lcdNumber_2->display(0);
            ui->spinBox_3->setValue(0);
            caud_out = 0;
            ui->dial_2->setEnabled(false);
        }
        
        double flujo_A = 0;
        double flujo_B = 0;
        
        if(A_puede_recibir && B_puede_recibir)
        {
            flujo_A += caud_out/2;
            ui->t2->setValue(flujo_A);
            flujo_B += caud_out/2;
            ui->t3->setValue(flujo_B);
            ui->dial_2->setEnabled(true);
            ui->spinBox_3->setEnabled(true);
        }
        
        if(A_puede_recibir && Bprohibido)
        {
            flujo_A += caud_out;
            ui->t2->setValue(flujo_A);
            ui->dial_2->setEnabled(true);
            ui->spinBox_3->setEnabled(true);
        }
        
        if(B_puede_recibir && Aprohibido)
        {
            flujo_B += caud_out;
            ui->t3->setValue(flujo_B);
            ui->dial_2->setEnabled(true);
            ui->spinBox_3->setEnabled(true);
        }

        if(Aprohibido && Bprohibido)
        {
            flujo_A=0;
            flujo_B=0;
            ui->dial_2->setEnabled(false);
            ui->spinBox_3->setEnabled(false);
        }

        double delta_t1 = caud_in - caud_out;
        ui->t1->setValue(nivel_t += delta_t1);

        double delta_t2 = flujo_A - caud_out_A;
        ui->t2->setValue(nivel_t2 += delta_t2);

        double delta_t3 = flujo_B - caud_out_B;
        ui->t3->setValue(nivel_t3 += delta_t3);
        

    }
    

    
}*/

void MainWindow::tanklevel()
{
    // Capacidades
    double cap_max    = ui->spinBox_2->value();
    double cap_max_A  = ui->spinBox_5->value();
    double cap_max_B  = ui->spinBox_4->value();

    // Paso de tiempo (tu timer es 1000 ms) y factor de aceleración
    double dt = 1.0;            // [s] por tick
    double simulacion = 100.0;  // factor para acelerar
    double dt_eff = dt * simulacion;

    // Caudales: diales en L/h -> pasamos a L/s
    double caud_in    = ui->dial_1->value() / 3600.0;
    double caud_out   = ui->dial_2->value() / 3600.0;
    double caud_out_A = ui->dial_3->value() / 3600.0;
    double caud_out_B = ui->dial_4->value() / 3600.0;

    // Mostrar (si querés en L/h, mostrás los valores originales del dial)
    ui->lcdNumber_1->display(ui->dial_1->value());
    ui->lcdNumber_2->display(ui->dial_2->value());
    ui->lcdNumber_3->display(ui->dial_3->value());
    ui->lcdNumber_4->display(ui->dial_4->value());

    // Niveles actuales
    double nivel_t  = ui->t1->value();
    double nivel_t2 = ui->t2->value();
    double nivel_t3 = ui->t3->value();

    // Habilitar/inhabilitar salidas por nivel bajo (10% de capacidad)
    bool nivel_t_bajo  = (nivel_t  <= 0.1 * cap_max);
    bool nivel_t2_bajo = (nivel_t2 <= 0.1 * cap_max_A);
    bool nivel_t3_bajo = (nivel_t3 <= 0.1 * cap_max_B);

    ui->dial_2->setEnabled(!nivel_t_bajo);
    ui->dial_3->setEnabled(!nivel_t2_bajo);
    ui->dial_4->setEnabled(!nivel_t3_bajo);

    // ------------------ Reparto desde T1 hacia A y B ------------------
    double flujo_A = 0.0; // L/s hacia T2
    double flujo_B = 0.0; // L/s hacia T3

    if ((nivel_t > 0.1 * cap_max) && (caud_out > 0.0)) {
        bool tanque_lleno_A = (ui->t2->value() >= cap_max_A);
        bool tanque_lleno_B = (ui->t3->value() >= cap_max_B);
        bool Aprohibido     = ui->checkBox_A->isChecked();
        bool Bprohibido     = ui->checkBox_B->isChecked();

        bool A_puede_recibir = (!tanque_lleno_A && !Aprohibido);
        bool B_puede_recibir = (!tanque_lleno_B && !Bprohibido);

        bool salida_bloqueada = ((tanque_lleno_A && tanque_lleno_B) ||
                                 (tanque_lleno_A && Bprohibido)     ||
                                 (Aprohibido     && Bprohibido)     ||
                                 (tanque_lleno_B && Aprohibido));

        if (salida_bloqueada) {
            // cerramos la salida, pero SIN tocar spinBox_3 (Qmáx)
            ui->dial_2->setValue(0);
            ui->lcdNumber_2->display(0);
            ui->dial_2->setEnabled(false);
        } else {
            if (A_puede_recibir && B_puede_recibir) {
                flujo_A = 0.5 * caud_out;
                flujo_B = 0.5 * caud_out;
                ui->dial_2->setEnabled(true);
                ui->spinBox_3->setEnabled(true);
            } else if (A_puede_recibir && !B_puede_recibir) {
                flujo_A = caud_out;
                ui->dial_2->setEnabled(true);
                ui->spinBox_3->setEnabled(true);
            } else if (!A_puede_recibir && B_puede_recibir) {
                flujo_B = caud_out;
                ui->dial_2->setEnabled(true);
                ui->spinBox_3->setEnabled(true);
            }
        }
    }

    // ------------------ Balance + integración ------------------
    // T1: entra caud_in, sale (flujo_A + flujo_B)
    double delta_t1 = (caud_in - (flujo_A + flujo_B)) * dt_eff;
    // T2: entra flujo_A, sale caud_out_A
    double delta_t2 = (flujo_A - caud_out_A) * dt_eff;
    // T3: entra flujo_B, sale caud_out_B
    double delta_t3 = (flujo_B - caud_out_B) * dt_eff;

    nivel_t  += delta_t1;
    nivel_t2 += delta_t2;
    nivel_t3 += delta_t3;

    // Clampeo [0, Cap]
    if (nivel_t  < 0) nivel_t  = 0;
    if (nivel_t  > cap_max)   nivel_t  = cap_max;
    if (nivel_t2 < 0) nivel_t2 = 0;
    if (nivel_t2 > cap_max_A) nivel_t2 = cap_max_A;
    if (nivel_t3 < 0) nivel_t3 = 0;
    if (nivel_t3 > cap_max_B) nivel_t3 = cap_max_B;

    // Si T1 llegó al tope, opcionalmente cerramos la entrada (sin tocar Qmáx)
    if (nivel_t >= cap_max) {
        ui->dial_1->setValue(0);
        ui->dial_1->setEnabled(false);
    } else {
        ui->dial_1->setEnabled(true);
    }

    // Reflejar niveles (si tus barras son int, el cast evita warnings)
    ui->t1->setValue((int)std::round(nivel_t));
    ui->t2->setValue((int)std::round(nivel_t2));
    ui->t3->setValue((int)std::round(nivel_t3));

    // Seguridad extra en salidas A/B según estado actual
    ui->dial_3->setEnabled((nivel_t2 > 0.1 * cap_max_A) && (nivel_t2 < cap_max_A));
    ui->dial_4->setEnabled((nivel_t3 > 0.1 * cap_max_B) && (nivel_t3 < cap_max_B));
}
