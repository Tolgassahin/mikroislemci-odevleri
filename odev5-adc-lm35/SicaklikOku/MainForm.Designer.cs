namespace SicaklikOku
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
			this.labelVeri = new System.Windows.Forms.Label();
			this.listBoxGelen = new System.Windows.Forms.ListBox();
			this.serialPort1 = new System.IO.Ports.SerialPort(this.components);
			this.SuspendLayout();
			this.labelPort.Location = new System.Drawing.Point(12, 15);
			this.labelPort.Name = "labelPort";
			this.labelPort.Size = new System.Drawing.Size(40, 23);
			this.labelPort.TabIndex = 0;
			this.labelPort.Text = "Port:";
			this.comboBoxPort.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
			this.comboBoxPort.Location = new System.Drawing.Point(58, 12);
			this.comboBoxPort.Name = "comboBoxPort";
			this.comboBoxPort.Size = new System.Drawing.Size(110, 21);
			this.comboBoxPort.TabIndex = 1;
			this.buttonYenile.Location = new System.Drawing.Point(174, 10);
			this.buttonYenile.Name = "buttonYenile";
			this.buttonYenile.Size = new System.Drawing.Size(75, 25);
			this.buttonYenile.TabIndex = 2;
			this.buttonYenile.Text = "Yenile";
			this.buttonYenile.UseVisualStyleBackColor = true;
			this.buttonYenile.Click += new System.EventHandler(this.ButtonYenileClick);
			this.buttonBaglan.Location = new System.Drawing.Point(255, 10);
			this.buttonBaglan.Name = "buttonBaglan";
			this.buttonBaglan.Size = new System.Drawing.Size(100, 25);
			this.buttonBaglan.TabIndex = 3;
			this.buttonBaglan.Text = "Bağlan";
			this.buttonBaglan.UseVisualStyleBackColor = true;
			this.buttonBaglan.Click += new System.EventHandler(this.ButtonBaglanClick);
			this.labelVeri.Font = new System.Drawing.Font("Consolas", 16F, System.Drawing.FontStyle.Bold);
			this.labelVeri.Location = new System.Drawing.Point(12, 50);
			this.labelVeri.Name = "labelVeri";
			this.labelVeri.Size = new System.Drawing.Size(400, 35);
			this.labelVeri.TabIndex = 4;
			this.labelVeri.Text = "Veri bekleniyor...";
			this.listBoxGelen.Font = new System.Drawing.Font("Consolas", 9F);
			this.listBoxGelen.FormattingEnabled = true;
			this.listBoxGelen.ItemHeight = 14;
			this.listBoxGelen.Location = new System.Drawing.Point(12, 95);
			this.listBoxGelen.Name = "listBoxGelen";
			this.listBoxGelen.Size = new System.Drawing.Size(400, 200);
			this.listBoxGelen.TabIndex = 5;
			this.serialPort1.BaudRate = 9600;
			this.serialPort1.DataReceived += new System.IO.Ports.SerialDataReceivedEventHandler(this.SerialPort1DataReceived);
			this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(424, 307);
			this.Controls.Add(this.listBoxGelen);
			this.Controls.Add(this.labelVeri);
			this.Controls.Add(this.buttonBaglan);
			this.Controls.Add(this.buttonYenile);
			this.Controls.Add(this.comboBoxPort);
			this.Controls.Add(this.labelPort);
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedSingle;
			this.MaximizeBox = false;
			this.Name = "MainForm";
			this.Text = "Tiva Sıcaklık";
			this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.MainFormFormClosing);
			this.ResumeLayout(false);
		}
		private System.Windows.Forms.Label labelPort;
		private System.Windows.Forms.ComboBox comboBoxPort;
		private System.Windows.Forms.Button buttonYenile;
		private System.Windows.Forms.Button buttonBaglan;
		private System.Windows.Forms.Label labelVeri;
		private System.Windows.Forms.ListBox listBoxGelen;
		private System.IO.Ports.SerialPort serialPort1;
	}
}
