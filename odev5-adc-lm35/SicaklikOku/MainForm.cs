using System;
using System.IO.Ports;
using System.Text;
using System.Windows.Forms;

namespace SicaklikOku
{
	
	
	public partial class MainForm : Form
	{
		public MainForm()
		{
			InitializeComponent();
			PortlariListele();
		}

		
		void PortlariListele()
		{
			comboBoxPort.Items.Clear();
			comboBoxPort.Items.AddRange(SerialPort.GetPortNames());
			if (comboBoxPort.Items.Count > 0)
				comboBoxPort.SelectedIndex = comboBoxPort.Items.Count - 1;
		}

		void ButtonYenileClick(object sender, EventArgs e)
		{
			PortlariListele();
		}

		void ButtonBaglanClick(object sender, EventArgs e)
		{
			if (serialPort1.IsOpen)
			{
				serialPort1.Close();
				buttonBaglan.Text = "Bağlan";
				comboBoxPort.Enabled = true;
				return;
			}

			if (comboBoxPort.SelectedItem == null)
			{
				MessageBox.Show("Port bulunamadı. Kartı takıp Yenile'ye basın.");
				return;
			}

			try
			{
				serialPort1.PortName = comboBoxPort.SelectedItem.ToString();
				serialPort1.BaudRate = 9600;        
				serialPort1.Encoding = Encoding.ASCII;
				serialPort1.NewLine = "\n";        
				serialPort1.ReadTimeout = 1000;
				serialPort1.Open();
				serialPort1.DiscardInBuffer();      
				buttonBaglan.Text = "Kes";
				comboBoxPort.Enabled = false;
			}
			catch (Exception hata)
			{
				MessageBox.Show("Port açılamadı: " + hata.Message);
			}
		}

		
		void SerialPort1DataReceived(object sender, SerialDataReceivedEventArgs e)
		{
			try
			{
				string satir = serialPort1.ReadLine().Trim();
				BeginInvoke(new Action<string>(Goster), satir);
			}
			catch (Exception)
			{
			}
		}

		void Goster(string satir)
		{
			labelVeri.Text = satir;
			listBoxGelen.Items.Insert(0, DateTime.Now.ToString("HH:mm:ss") + "   " + satir);
			if (listBoxGelen.Items.Count > 100)
				listBoxGelen.Items.RemoveAt(100);
		}

		void MainFormFormClosing(object sender, FormClosingEventArgs e)
		{
			if (serialPort1.IsOpen)
				serialPort1.Close();
		}
	}
}
