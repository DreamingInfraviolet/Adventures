namespace AsuroGUI
{
    partial class Form1
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.splitContainer1 = new System.Windows.Forms.SplitContainer();
            this.leftLedColour = new System.Windows.Forms.ComboBox();
            this.label1 = new System.Windows.Forms.Label();
            this.label2 = new System.Windows.Forms.Label();
            this.rightLedColour = new System.Windows.Forms.ComboBox();
            this.label3 = new System.Windows.Forms.Label();
            this.statusLedColour = new System.Windows.Forms.ComboBox();
            this.label4 = new System.Windows.Forms.Label();
            this.frontLedColour = new System.Windows.Forms.ComboBox();
            this.label5 = new System.Windows.Forms.Label();
            this.comboBox5 = new System.Windows.Forms.ComboBox();
            this.label6 = new System.Windows.Forms.Label();
            this.comboBox6 = new System.Windows.Forms.ComboBox();
            this.BothWheelsSlider = new System.Windows.Forms.TrackBar();
            this.LeftWheelSlider = new System.Windows.Forms.TrackBar();
            this.RightWheelSlider = new System.Windows.Forms.TrackBar();
            this.BothWheels = new System.Windows.Forms.Label();
            this.label7 = new System.Windows.Forms.Label();
            this.label8 = new System.Windows.Forms.Label();
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer1)).BeginInit();
            this.splitContainer1.Panel1.SuspendLayout();
            this.splitContainer1.Panel2.SuspendLayout();
            this.splitContainer1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.BothWheelsSlider)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.LeftWheelSlider)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.RightWheelSlider)).BeginInit();
            this.SuspendLayout();
            // 
            // splitContainer1
            // 
            this.splitContainer1.Dock = System.Windows.Forms.DockStyle.Fill;
            this.splitContainer1.Location = new System.Drawing.Point(0, 0);
            this.splitContainer1.Name = "splitContainer1";
            // 
            // Panel1
            // 
            this.splitContainer1.Panel1.Controls.Add(this.label3);
            this.splitContainer1.Panel1.Controls.Add(this.statusLedColour);
            this.splitContainer1.Panel1.Controls.Add(this.label2);
            this.splitContainer1.Panel1.Controls.Add(this.rightLedColour);
            this.splitContainer1.Panel1.Controls.Add(this.label1);
            this.splitContainer1.Panel1.Controls.Add(this.leftLedColour);
            this.splitContainer1.Panel1.Controls.Add(this.label4);
            this.splitContainer1.Panel1.Controls.Add(this.frontLedColour);
            this.splitContainer1.Panel1.Controls.Add(this.label5);
            this.splitContainer1.Panel1.Controls.Add(this.comboBox5);
            this.splitContainer1.Panel1.Controls.Add(this.label6);
            this.splitContainer1.Panel1.Controls.Add(this.comboBox6);
            this.splitContainer1.Panel1.Paint += new System.Windows.Forms.PaintEventHandler(this.splitContainer1_Panel1_Paint);
            // 
            // splitContainer1.Panel2
            // 
            this.splitContainer1.Panel2.Controls.Add(this.label8);
            this.splitContainer1.Panel2.Controls.Add(this.label7);
            this.splitContainer1.Panel2.Controls.Add(this.BothWheels);
            this.splitContainer1.Panel2.Controls.Add(this.RightWheelSlider);
            this.splitContainer1.Panel2.Controls.Add(this.LeftWheelSlider);
            this.splitContainer1.Panel2.Controls.Add(this.BothWheelsSlider);
            this.splitContainer1.Panel2.Paint += new System.Windows.Forms.PaintEventHandler(this.splitContainer1_Panel2_Paint);
            this.splitContainer1.Size = new System.Drawing.Size(1104, 662);
            this.splitContainer1.SplitterDistance = 439;
            this.splitContainer1.TabIndex = 0;
            // 
            // leftLedColour
            // 
            this.leftLedColour.FormattingEnabled = true;
            this.leftLedColour.Items.AddRange(new object[] {
            "Off",
            "On"});
            this.leftLedColour.Location = new System.Drawing.Point(149, 48);
            this.leftLedColour.Name = "leftLedColour";
            this.leftLedColour.Size = new System.Drawing.Size(121, 21);
            this.leftLedColour.TabIndex = 0;
            this.leftLedColour.SelectedIndexChanged += new System.EventHandler(this.comboBox1_SelectedIndexChanged);
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(63, 56);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(49, 13);
            this.label1.TabIndex = 1;
            this.label1.Text = "Left LED";
            this.label1.Click += new System.EventHandler(this.label1_Click);
            // 
            // label2
            // 
            this.label2.AutoSize = true;
            this.label2.Location = new System.Drawing.Point(63, 83);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(56, 13);
            this.label2.TabIndex = 3;
            this.label2.Text = "Right LED";
            this.label2.Click += new System.EventHandler(this.label2_Click);
            // 
            // rightLedColour
            // 
            this.rightLedColour.FormattingEnabled = true;
            this.rightLedColour.Items.AddRange(new object[] {
            "Off",
            "On"});
            this.rightLedColour.Location = new System.Drawing.Point(149, 75);
            this.rightLedColour.Name = "rightLedColour";
            this.rightLedColour.Size = new System.Drawing.Size(121, 21);
            this.rightLedColour.TabIndex = 2;
            this.rightLedColour.SelectedIndexChanged += new System.EventHandler(this.rightLedColour_SelectedIndexChanged);
            // 
            // label3
            // 
            this.label3.AutoSize = true;
            this.label3.Location = new System.Drawing.Point(63, 137);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(61, 13);
            this.label3.TabIndex = 5;
            this.label3.Text = "Status LED";
            // 
            // statusLedColour
            // 
            this.statusLedColour.FormattingEnabled = true;
            this.statusLedColour.Items.AddRange(new object[] {
            "Off",
            "Green",
            "Red",
            "Yellow"});
            this.statusLedColour.Location = new System.Drawing.Point(149, 129);
            this.statusLedColour.Name = "statusLedColour";
            this.statusLedColour.Size = new System.Drawing.Size(121, 21);
            this.statusLedColour.TabIndex = 4;
            this.statusLedColour.SelectedIndexChanged += new System.EventHandler(this.comboBox3_SelectedIndexChanged);
            // 
            // label4
            // 
            this.label4.AutoSize = true;
            this.label4.Location = new System.Drawing.Point(63, 110);
            this.label4.Name = "label4";
            this.label4.Size = new System.Drawing.Size(55, 13);
            this.label4.TabIndex = 5;
            this.label4.Text = "Front LED";
            // 
            // frontLedColour
            // 
            this.frontLedColour.FormattingEnabled = true;
            this.frontLedColour.Items.AddRange(new object[] {
            "Off",
            "On"});
            this.frontLedColour.Location = new System.Drawing.Point(149, 102);
            this.frontLedColour.Name = "frontLedColour";
            this.frontLedColour.Size = new System.Drawing.Size(121, 21);
            this.frontLedColour.TabIndex = 4;
            this.frontLedColour.SelectedIndexChanged += new System.EventHandler(this.frontLedColour_SelectedIndexChanged);
            // 
            // label5
            // 
            this.label5.AutoSize = true;
            this.label5.Location = new System.Drawing.Point(63, 83);
            this.label5.Name = "label5";
            this.label5.Size = new System.Drawing.Size(56, 13);
            this.label5.TabIndex = 3;
            this.label5.Text = "Right LED";
            // 
            // comboBox5
            // 
            this.comboBox5.FormattingEnabled = true;
            this.comboBox5.Location = new System.Drawing.Point(149, 75);
            this.comboBox5.Name = "comboBox5";
            this.comboBox5.Size = new System.Drawing.Size(121, 21);
            this.comboBox5.TabIndex = 2;
            // 
            // label6
            // 
            this.label6.AutoSize = true;
            this.label6.Location = new System.Drawing.Point(63, 56);
            this.label6.Name = "label6";
            this.label6.Size = new System.Drawing.Size(49, 13);
            this.label6.TabIndex = 1;
            this.label6.Text = "Left LED";
            // 
            // comboBox6
            // 
            this.comboBox6.FormattingEnabled = true;
            this.comboBox6.Location = new System.Drawing.Point(149, 48);
            this.comboBox6.Name = "comboBox6";
            this.comboBox6.Size = new System.Drawing.Size(121, 21);
            this.comboBox6.TabIndex = 0;
            // 
            // BothWheelsSlider
            // 
            this.BothWheelsSlider.Location = new System.Drawing.Point(106, 120);
            this.BothWheelsSlider.Maximum = 255;
            this.BothWheelsSlider.Minimum = -255;
            this.BothWheelsSlider.Name = "BothWheelsSlider";
            this.BothWheelsSlider.Size = new System.Drawing.Size(543, 45);
            this.BothWheelsSlider.TabIndex = 0;
            this.BothWheelsSlider.Scroll += new System.EventHandler(this.BothWheelsSlider_Scroll);
            // 
            // LeftWheelSlider
            // 
            this.LeftWheelSlider.Location = new System.Drawing.Point(106, 171);
            this.LeftWheelSlider.Maximum = 255;
            this.LeftWheelSlider.Minimum = -255;
            this.LeftWheelSlider.Name = "LeftWheelSlider";
            this.LeftWheelSlider.Size = new System.Drawing.Size(543, 45);
            this.LeftWheelSlider.TabIndex = 1;
            this.LeftWheelSlider.Scroll += new System.EventHandler(this.LeftWheelSlider_Scroll);
            // 
            // RightWheelSlider
            // 
            this.RightWheelSlider.Location = new System.Drawing.Point(106, 222);
            this.RightWheelSlider.Maximum = 255;
            this.RightWheelSlider.Minimum = -255;
            this.RightWheelSlider.Name = "RightWheelSlider";
            this.RightWheelSlider.RightToLeftLayout = true;
            this.RightWheelSlider.Size = new System.Drawing.Size(543, 45);
            this.RightWheelSlider.TabIndex = 2;
            this.RightWheelSlider.Scroll += new System.EventHandler(this.RightWheelSlider_Scroll);
            // 
            // BothWheels
            // 
            this.BothWheels.AutoSize = true;
            this.BothWheels.Location = new System.Drawing.Point(15, 120);
            this.BothWheels.Name = "BothWheels";
            this.BothWheels.Size = new System.Drawing.Size(68, 13);
            this.BothWheels.TabIndex = 3;
            this.BothWheels.Text = "Both Wheels";
            this.BothWheels.Click += new System.EventHandler(this.label7_Click);
            // 
            // label7
            // 
            this.label7.AutoSize = true;
            this.label7.Location = new System.Drawing.Point(15, 171);
            this.label7.Name = "label7";
            this.label7.Size = new System.Drawing.Size(59, 13);
            this.label7.TabIndex = 4;
            this.label7.Text = "Left Wheel";
            // 
            // label8
            // 
            this.label8.AutoSize = true;
            this.label8.Location = new System.Drawing.Point(15, 222);
            this.label8.Name = "label8";
            this.label8.Size = new System.Drawing.Size(66, 13);
            this.label8.TabIndex = 5;
            this.label8.Text = "Right Wheel";
            // 
            // Form1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(1104, 662);
            this.Controls.Add(this.splitContainer1);
            this.Name = "Form1";
            this.Text = "Form1";
            this.Load += new System.EventHandler(this.Form1_Load);
            this.splitContainer1.Panel1.ResumeLayout(false);
            this.splitContainer1.Panel1.PerformLayout();
            this.splitContainer1.Panel2.ResumeLayout(false);
            this.splitContainer1.Panel2.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer1)).EndInit();
            this.splitContainer1.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.BothWheelsSlider)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.LeftWheelSlider)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.RightWheelSlider)).EndInit();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.SplitContainer splitContainer1;
        private System.Windows.Forms.ComboBox leftLedColour;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.Label label3;
        private System.Windows.Forms.ComboBox statusLedColour;
        private System.Windows.Forms.Label label2;
        private System.Windows.Forms.ComboBox rightLedColour;
        private System.Windows.Forms.Label label4;
        private System.Windows.Forms.ComboBox frontLedColour;
        private System.Windows.Forms.Label label5;
        private System.Windows.Forms.ComboBox comboBox5;
        private System.Windows.Forms.Label label6;
        private System.Windows.Forms.ComboBox comboBox6;
        private System.Windows.Forms.Label BothWheels;
        private System.Windows.Forms.TrackBar RightWheelSlider;
        private System.Windows.Forms.TrackBar LeftWheelSlider;
        private System.Windows.Forms.TrackBar BothWheelsSlider;
        private System.Windows.Forms.Label label8;
        private System.Windows.Forms.Label label7;
    }
}

