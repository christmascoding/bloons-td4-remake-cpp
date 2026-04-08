package bloonstd4_fla
{
   import flash.accessibility.*;
   import flash.display.*;
   import flash.errors.*;
   import flash.events.*;
   import flash.external.*;
   import flash.filters.*;
   import flash.geom.*;
   import flash.media.*;
   import flash.net.*;
   import flash.system.*;
   import flash.text.*;
   import flash.text.ime.*;
   import flash.ui.*;
   import flash.utils.*;
   
   [Embed(source="/_assets/assets.swf", symbol="symbol1411")]
   public dynamic class chooseDiffbox_288 extends MovieClip
   {
      
      public var output_txt:TextField;
      
      public var cancelbtn:SimpleButton;
      
      public var medDiffBtn:MovieClip;
      
      public var hardDiffBtn:MovieClip;
      
      public var doublecashmode:MovieClip;
      
      public var apopalypsemode:MovieClip;
      
      public var donthitme:SimpleButton;
      
      public var sandboxmode:MovieClip;
      
      public var easyDiffBtn:MovieClip;
      
      public var suffixbit:String;
      
      public function chooseDiffbox_288()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function donothing(param1:MouseEvent) : *
      {
      }
      
      public function cancelchoose(param1:MouseEvent) : *
      {
         visible = false;
         parent.mainmenu.visible = true;
      }
      
      public function rollOverEasy(param1:Event) : *
      {
         this.output_txt.text = "On easy, stuff is quite cheap to buy and you have 200 lives. There are 50 rounds to pass.";
      }
      
      public function rollOverMed(param1:Event) : *
      {
         this.output_txt.text = "On medium, stuff is fairly priced and you have 150 lives. There are 60 rounds to pass.";
      }
      
      public function rollOverHard(param1:Event) : *
      {
         this.output_txt.text = "On hard, stuff is expensive and you only have 100 lives, and you have to pass 75 gruelling rounds.";
      }
      
      public function rollOverSand(param1:Event) : *
      {
         if(parent.userProfile.data.towerUnlocks[25] != 1)
         {
            this.showFrame3(param1);
         }
         this.output_txt.text = "Sandbox Mode is unlocked at Rank 26. In the sandbox you have unlimited money and lives and can choose which bloons come and when.";
      }
      
      public function rollOverApop(param1:Event) : *
      {
         if(parent.userProfile.data.towerUnlocks[30] != 1)
         {
            this.showFrame3(param1);
         }
         this.output_txt.text = "Apopalypse Mode is unlocked at Rank 31. Bloons will come non-stop until you run out of lives.";
      }
      
      public function clickEasy(param1:Event) : *
      {
         this.suffixbit = "On easy, stuff is quite cheap to buy and you have 200 lives. There are 50 rounds to pass.";
         parent.SetDiff("easy");
         parent.gameMode = "normalmode";
         this.startGame();
      }
      
      public function clickMed(param1:Event) : *
      {
         this.suffixbit = "On medium, stuff is fairly priced and you have 150 lives. There are 60 rounds to pass.";
         parent.SetDiff("medium");
         parent.gameMode = "normalmode";
         this.startGame();
      }
      
      public function clickHard(param1:Event) : *
      {
         this.suffixbit = "On hard, stuff is expensive and you only have 100 lives, and you have to pass 75 gruelling rounds.";
         parent.SetDiff("hard");
         parent.gameMode = "normalmode";
         this.startGame();
      }
      
      public function startGame() : *
      {
         visible = false;
         parent.startrnd_btn.visible = true;
         switch(parent.gameMode)
         {
            case "normalmode":
               parent.Output("Welcome to Bloons® Tower Defense 4! \n" + this.suffixbit);
               parent.sandboxui.visible = false;
               break;
            case "sandboxmode":
               parent.sandboxui.visible = true;
               parent.Output("Welcome to the Sandbox. Create bloons to pop by clicking the buttons at the top.");
               break;
            case "apopalypsemode":
               parent.sandboxui.visible = false;
               parent.Output("Apopalypse Mode! Bloons will get stronger over time and never stop coming. Click start to begin.");
         }
         parent.challenge = 0;
         parent.limitTowers = [1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1];
         parent.Init();
      }
      
      public function updateOptions() : *
      {
         this.doublecashmode.enabled = false;
         this.sandboxmode.enabled = false;
         this.apopalypsemode.enabled = false;
         this.sandboxmode.removeEventListener(MouseEvent.CLICK,this.startSandbox);
         this.apopalypsemode.removeEventListener(MouseEvent.CLICK,this.startApopalypse);
         this.doublecashmode.removeEventListener(MouseEvent.ROLL_OVER,this.showFrame3);
         this.doublecashmode.removeEventListener(MouseEvent.ROLL_OUT,this.hideFrame3);
         this.doublecashmode.removeEventListener(MouseEvent.CLICK,this.buyDoubleCash);
         this.sandboxmode.removeEventListener(MouseEvent.ROLL_OVER,this.showFrame3);
         this.apopalypsemode.removeEventListener(MouseEvent.ROLL_OVER,this.showFrame3);
         this.sandboxmode.removeEventListener(MouseEvent.ROLL_OUT,this.hideFrame3);
         this.apopalypsemode.removeEventListener(MouseEvent.ROLL_OUT,this.hideFrame3);
         if(parent.NK_Items.doublecash == 1)
         {
            this.doublecashmode.addEventListener(MouseEvent.CLICK,this.toggleDoubleCash);
            this.doublecashmode.enabled = true;
         }
         else
         {
            this.doublecashmode.addEventListener(MouseEvent.ROLL_OVER,this.showFrame3);
            this.doublecashmode.addEventListener(MouseEvent.ROLL_OUT,this.hideFrame3);
            this.doublecashmode.addEventListener(MouseEvent.CLICK,this.buyDoubleCash);
         }
         if(parent.userProfile.data.towerUnlocks[25] == 1)
         {
            this.sandboxmode.addEventListener(MouseEvent.CLICK,this.startSandbox);
         }
         else
         {
            this.sandboxmode.addEventListener(MouseEvent.ROLL_OUT,this.hideFrame3);
         }
         if(parent.userProfile.data.towerUnlocks[30] == 1)
         {
            this.apopalypsemode.addEventListener(MouseEvent.CLICK,this.startApopalypse);
         }
         else
         {
            this.apopalypsemode.addEventListener(MouseEvent.ROLL_OUT,this.hideFrame3);
         }
      }
      
      public function startSandbox(param1:Event) : *
      {
         parent.SetDiff("medium");
         parent.gameMode = "sandboxmode";
         this.startGame();
      }
      
      public function startApopalypse(param1:Event) : *
      {
         parent.SetDiff("medium");
         parent.gameMode = "apopalypsemode";
         this.startGame();
      }
      
      public function toggleDoubleCash(param1:Event) : *
      {
         if(this.doublecashmode.currentFrame == 1)
         {
            this.doublecashmode.gotoAndStop(2);
            parent.doubleCash = true;
         }
         else if(this.doublecashmode.currentFrame == 2)
         {
            this.doublecashmode.gotoAndStop(1);
            parent.doubleCash = false;
         }
      }
      
      public function buyDoubleCash(param1:Event) : *
      {
         parent.showItemStore("doublecash");
      }
      
      public function showFrame3(param1:Event) : *
      {
         param1.currentTarget.gotoAndStop(3);
      }
      
      public function hideFrame3(param1:Event) : *
      {
         param1.currentTarget.gotoAndStop(1);
      }
      
      internal function frame1() : *
      {
         this.donthitme.addEventListener(MouseEvent.MOUSE_DOWN,this.donothing);
         this.cancelbtn.addEventListener(MouseEvent.MOUSE_DOWN,this.cancelchoose);
         this.easyDiffBtn.addEventListener(MouseEvent.CLICK,this.clickEasy);
         this.medDiffBtn.addEventListener(MouseEvent.CLICK,this.clickMed);
         this.hardDiffBtn.addEventListener(MouseEvent.CLICK,this.clickHard);
         this.easyDiffBtn.addEventListener(MouseEvent.ROLL_OVER,this.rollOverEasy);
         this.medDiffBtn.addEventListener(MouseEvent.ROLL_OVER,this.rollOverMed);
         this.hardDiffBtn.addEventListener(MouseEvent.ROLL_OVER,this.rollOverHard);
         this.sandboxmode.addEventListener(MouseEvent.ROLL_OVER,this.rollOverSand);
         this.apopalypsemode.addEventListener(MouseEvent.ROLL_OVER,this.rollOverApop);
         this.easyDiffBtn.buttonMode = true;
         this.medDiffBtn.buttonMode = true;
         this.hardDiffBtn.buttonMode = true;
         this.sandboxmode.buttonMode = true;
         this.apopalypsemode.buttonMode = true;
         this.suffixbit = "";
         this.updateOptions();
      }
   }
}

