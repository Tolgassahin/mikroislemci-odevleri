namespace SaatGonder
{
	partial class MainForm
	{
		private System.ComponentModel.IContainer components = null;

		protected override void Dispose(bool disposing)
		{
			if (disposing) {
				if (components != null) {
					components.Dispose();
				}
			}
			base.Dispose(disposing);
		}

		private void InitializeComponent()
		{
			this.components = new System.ComponentModel.Container();
			this.labelPort = new System.Windows.Forms.Label();
			this.comboBoxPort = new System.Windows.Forms.ComboBox();
			this.buttonYenile = new System.Windows.Forms.Button();
			this.buttonBaglan = new System.Windows.Forms.Button();
			this.labelSaat = new System.Windows.Forms.Label();
			this.TextBoxSaat = new System.Windows.Forms.TextBox();
			this.buttonSaatGonder = new System.Windows.Forms.Button();
			this.labelVeri = new System.Windows.Forms.Label();
			this.textBoxVeri = new System.Windows.Forms.TextBox();
			this.buttonGonder = new System.Windows.Forms.Button();
			this.labelDurum = new System.Windows.Forms.Label();
			this.serialPort1 = new System.IO.Ports.SerialPort(this.components);
			this.timer1 = new System.Windows.Forms.Timer(this.components);
			this.SuspendLayout();
			this.labelPort.Location = new System.Drawing.Point(12, 15);
			this.labelPort.Name = "labelPort";
			this.labelPort.Size = new System.Drawing.Size(110, 23);
			this.labelPort.TabIndex = 0;
			this.labelPort.Text = "Port:";
			this.comboBoxPort.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
			this.comboBoxPort.Location = new System.Drawing.Point(128, 12);
			this.comboBoxPort.Name = "comboBoxPort";
			this.comboBoxPort.Size = new System.Drawing.Size(110, 21);
			this.comboBoxPort.TabIndex = 1;
			this.buttonYenile.Location = new System.Drawing.Point(244, 10);
			this.buttonYenile.Name = "buttonYenile";
			this.buttonYenile.Size = new System.Drawing.Size(75, 25);
			this.buttonYenile.TabIndex = 2;
			this.buttonYenile.Text = "Yenile";
			this.buttonYenile.UseVisualStyleBackColor = true;
			this.buttonYenile.Click += new System.EventHandler(this.ButtonYenileClick);
			this.buttonBaglan.Location = new System.Drawing.Point(325, 10);
			this.buttonBaglan.Name = "buttonBaglan";
			this.buttonBaglan.Size = new System.Drawing.Size(100, 25);
			this.buttonBaglan.TabIndex = 3;
			this.buttonBaglan.Text = "Bağlan";
			this.buttonBaglan.UseVisualStyleBackColor = true;
			this.buttonBaglan.Click += new System.EventHandler(this.ButtonBaglanClick);
			this.labelSaat.Location = new System.Drawing.Point(12, 55);
			this.labelSaat.Name = "labelSaat";
			this.labelSaat.Size = new System.Drawing.Size(110, 23);
			this.labelSaat.TabIndex = 4;
			this.labelSaat.Text = "Windows saati:";
			this.TextBoxSaat.Location = new System.Drawing.Point(128, 52);
			this.TextBoxSaat.Name = "TextBoxSaat";
			this.TextBoxSaat.ReadOnly = true;
			this.TextBoxSaat.Size = new System.Drawing.Size(191, 20);
			this.TextBoxSaat.TabIndex = 5;
			this.buttonSaatGonder.Location = new System.Drawing.Point(325, 50);
			this.buttonSaatGonder.Name = "buttonSaatGonder";
			this.buttonSaatGonder.Size = new System.Drawing.Size(100, 25);
			this.buttonSaatGonder.TabIndex = 6;
			this.buttonSaatGonder.Text = "Saati Gönder";
			this.buttonSaatGonder.UseVisualStyleBackColor = true;
			this.buttonSaatGonder.Click += new System.EventHandler(this.ButtonSaatGonderClick);
			this.labelVeri.Location = new System.Drawing.Point(12, 95);
			this.labelVeri.Name = "labelVeri";
			this.labelVeri.Size = new System.Drawing.Size(110, 23);
			this.labelVeri.TabIndex = 7;
			this.labelVeri.Text = "Giden veri:";
			this.textBoxVeri.Location = new System.Drawing.Point(128, 92);
			this.textBoxVeri.MaxLength = 16;
			this.textBoxVeri.Name = "textBoxVeri";
			this.textBoxVeri.Size = new System.Drawing.Size(191, 20);
			this.textBoxVeri.TabIndex = 8;
			this.buttonGonder.Location = new System.Drawing.Point(325, 90);
			this.buttonGonder.Name = "buttonGonder";
			this.buttonGonder.Size = new System.Drawing.Size(100, 25);
			this.buttonGonder.TabIndex = 9;
			this.buttonGonder.Text = "Gönder";
			this.buttonGonder.UseVisualStyleBackColor = true;
			this.buttonGonder.Click += new System.EventHandler(this.ButtonGonderClick);
			this.labelDurum.Location = new System.Drawing.Point(12, 135);
			this.labelDurum.Name = "labelDurum";
			this.labelDurum.Size = new System.Drawing.Size(413, 23);
			this.labelDurum.TabIndex = 10;
			this.labelDurum.Text = "Bağlı değil.";
			this.serialPort1.BaudRate = 9600;
			this.timer1.Interval = 1000;
			this.timer1.Tick += new System.EventHandler(this.Timer1Tick);
			this.AcceptButton = this.buttonGonder;
			this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(440, 170);
			this.Controls.Add(this.labelDurum);
			this.Controls.Add(this.buttonGonder);
			this.Controls.Add(this.textBoxVeri);
			this.Controls.Add(this.labelVeri);
			this.Controls.Add(this.buttonSaatGonder);
			this.Controls.Add(this.TextBoxSaat);
			this.Controls.Add(this.labelSaat);
			this.Controls.Add(this.buttonBaglan);
			this.Controls.Add(this.buttonYenile);
			this.Controls.Add(this.comboBoxPort);
			this.Controls.Add(this.labelPort);
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedSingle;
			this.MaximizeBox = false;
			this.Name = "MainForm";
			this.Text = "Tiva Saat Gönder";
			this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.MainFormFormClosing);
			this.ResumeLayout(false);
			this.PerformLayout();
		}
		private System.Windows.Forms.Label labelPort;
		private System.Windows.Forms.ComboBox comboBoxPort;
		private System.Windows.Forms.Button buttonYenile;
		private System.Windows.Forms.Button buttonBaglan;
		private System.Windows.Forms.Label labelSaat;
		private System.Windows.Forms.TextBox TextBoxSaat;
		private System.Windows.Forms.Button buttonSaatGonder;
		private System.Windows.Forms.Label labelVeri;
		private System.Windows.Forms.TextBox textBoxVeri;
		private System.Windows.Forms.Button buttonGonder;
		private System.Windows.Forms.Label labelDurum;
		private System.IO.Ports.SerialPort serialPort1;
		private System.Windows.Forms.Timer timer1;
	}
}
