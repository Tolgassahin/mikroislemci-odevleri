using System;
using System.IO.Ports;
using System.Text;
using System.Windows.Forms;

namespace SaatGonder
{
	public partial class MainForm : Form
	{
		public MainForm()
		{
			InitializeComponent();
			PortlariListele();
			SaatiGoster();
			timer1.Start();
		}

		void PortlariListele()
		{
			comboBoxPort.Items.Clear();
			comboBoxPort.Items.AddRange(SerialPort.GetPortNames());
			if (comboBoxPort.Items.Count > 0)
				comboBoxPort.SelectedIndex = comboBoxPort.Items.Count - 1;
		}

		void SaatiGoster()
		{
			TextBoxSaat.Text = DateTime.Now.ToString("HH:mm:ss");
		}

		string TurkceHarfleriDegistir(string yazi)
		{
			string turkce = "şŞğĞıİöÖüÜçÇ";
			string ingilizce = "sSgGiIoOuUcC";
			for (int i = 0; i < turkce.Length; i++)
				yazi = yazi.Replace(turkce[i], ingilizce[i]);
			return yazi;
		}

		void Gonder(string mesaj)
		{
			if (!serialPort1.IsOpen)
			{
				MessageBox.Show("Önce bir port seçip Bağlan'a basın.");
				return;
			}
			serialPort1.Write(mesaj);
			labelDurum.Text = "Gönderildi: " + mesaj.Replace("\n", "\\n");
		}

		void Timer1Tick(object sender, EventArgs e)
		{
			SaatiGoster();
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
				labelDurum.Text = "Bağlantı kapatıldı.";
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
				serialPort1.Open();
				buttonBaglan.Text = "Kes";
				comboBoxPort.Enabled = false;
				labelDurum.Text = serialPort1.PortName + " açıldı.";
			}
			catch (Exception hata)
			{
				MessageBox.Show("Port açılamadı: " + hata.Message);
			}
		}

		void ButtonSaatGonderClick(object sender, EventArgs e)
		{
			SaatiGoster();
			Gonder("#" + TextBoxSaat.Text);
		}

		void ButtonGonderClick(object sender, EventArgs e)
		{
			string yazi = TurkceHarfleriDegistir(textBoxVeri.Text);
			Gonder("*" + yazi + "\n");
		}

		void MainFormFormClosing(object sender, FormClosingEventArgs e)
		{
			if (serialPort1.IsOpen)
				serialPort1.Close();
		}
	}
}
