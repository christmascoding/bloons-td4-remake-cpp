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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol1170")]
   public dynamic class mainmenu_50 extends MovieClip
   {
      
      public var challengetab:MovieClip;
      
      public var extrastab:MovieClip;
      
      public var mainmenubtn:SimpleButton;
      
      public var normaltab:MovieClip;
      
      public var premiumtab:MovieClip;
      
      public var i:int;
      
      public function mainmenu_50()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function gotoMainMenu(param1:Event) : *
      {
         parent.yesimsure();
      }
      
      public function gotoPrem(param1:Event) : *
      {
         this.normaltab.visible = false;
         this.premiumtab.visible = true;
         this.extrastab.visible = false;
         this.challengetab.visible = false;
      }
      
      public function gotoNorm(param1:Event) : *
      {
         this.normaltab.visible = true;
         this.premiumtab.visible = false;
         this.extrastab.visible = false;
         this.challengetab.visible = false;
      }
      
      public function gotoExtras(param1:Event) : *
      {
         this.normaltab.visible = false;
         this.premiumtab.visible = false;
         this.extrastab.visible = true;
         this.challengetab.visible = false;
      }
      
      public function gotoChall(param1:Event) : *
      {
         this.normaltab.visible = false;
         this.premiumtab.visible = false;
         this.extrastab.visible = false;
         this.challengetab.visible = true;
      }
      
      public function challengeClickHandler(param1:MouseEvent) : *
      {
         var _loc2_:int = int(param1.target.name.substr(9));
         this.doSetChallenge(_loc2_);
      }
      
      public function clickHandler(param1:MouseEvent) : *
      {
         var _loc2_:int = int(param1.target.name.substr(11));
         this.doSetTrack(_loc2_);
      }
      
      public function doSetChallenge(param1:int) : *
      {
         parent.setChallenge(param1);
         visible = false;
         parent.chooseDiffBox.visible = false;
      }
      
      public function doSetTrack(param1:int) : *
      {
         parent.setTrack(param1);
         visible = false;
         parent.chooseDiffBox.visible = true;
         parent.chooseDiffBox.updateOptions();
         if(parent.userProfile.data.userRank)
         {
            parent.output.myrank_txt.text = parent.userProfile.data.userRank;
         }
         else
         {
            parent.output.myrank_txt.text = "1";
         }
      }
      
      internal function frame1() : *
      {
         this.premiumtab.changetab_btn1.addEventListener(MouseEvent.CLICK,this.gotoNorm);
         this.extrastab.changetab_btn1.addEventListener(MouseEvent.CLICK,this.gotoNorm);
         this.normaltab.changetab_btn2.addEventListener(MouseEvent.CLICK,this.gotoExtras);
         this.premiumtab.changetab_btn2.addEventListener(MouseEvent.CLICK,this.gotoExtras);
         this.extrastab.changetab_btn2.addEventListener(MouseEvent.CLICK,this.gotoPrem);
         this.normaltab.changetab_btn1.addEventListener(MouseEvent.CLICK,this.gotoPrem);
         this.normaltab.changetab_btn3.addEventListener(MouseEvent.CLICK,this.gotoChall);
         this.extrastab.changetab_btn3.addEventListener(MouseEvent.CLICK,this.gotoChall);
         this.premiumtab.changetab_btn3.addEventListener(MouseEvent.CLICK,this.gotoChall);
         this.challengetab.changetab_btn1.addEventListener(MouseEvent.CLICK,this.gotoNorm);
         this.challengetab.changetab_btn2.addEventListener(MouseEvent.CLICK,this.gotoPrem);
         this.challengetab.changetab_btn3.addEventListener(MouseEvent.CLICK,this.gotoExtras);
         this.mainmenubtn.addEventListener(MouseEvent.CLICK,this.gotoMainMenu);
         if(parent.chooseDiffBox)
         {
            parent.chooseDiffBox.visible = false;
         }
         this.i = 1;
         while(this.i < 7)
         {
            if(this.i != 5)
            {
               this.normaltab["trackselect" + this.i].addEventListener(MouseEvent.CLICK,this.clickHandler);
               this.normaltab["trackselect" + this.i].buttonMode = true;
               if(this.normaltab["medal" + this.i].strap)
               {
                  this.normaltab["medal" + this.i].strap.gotoAndStop(this.i);
               }
            }
            ++this.i;
         }
         this.i = 12;
         this.normaltab["trackselect" + this.i].addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.normaltab["trackselect" + this.i].buttonMode = true;
         if(this.normaltab["medal" + this.i].strap)
         {
            this.normaltab["medal" + this.i].strap.gotoAndStop(this.i);
         }
         this.i = 14;
         while(this.i < 17)
         {
            this.normaltab["trackselect" + this.i].addEventListener(MouseEvent.CLICK,this.clickHandler);
            this.normaltab["trackselect" + this.i].buttonMode = true;
            if(this.normaltab["medal" + this.i].strap)
            {
               this.normaltab["medal" + this.i].strap.gotoAndStop(this.i);
            }
            ++this.i;
         }
         this.i = 5;
         while(this.i < 14)
         {
            if(!(this.i == 12 || this.i == 6))
            {
               this.premiumtab["trackselect" + this.i].addEventListener(MouseEvent.CLICK,this.clickHandler);
               if(this.premiumtab["medal" + this.i].strap)
               {
                  this.premiumtab["medal" + this.i].strap.gotoAndStop(this.i);
               }
            }
            ++this.i;
         }
         this.i = 1;
         while(this.i < 5)
         {
            this.challengetab["challenge" + this.i].addEventListener(MouseEvent.CLICK,this.challengeClickHandler);
            this.challengetab["challenge" + this.i].buttonMode = true;
            var _loc1_:* = this;
            var _loc2_:* = _loc1_.i + 1;
            _loc1_.i = _loc2_;
         }
         parent.UpdateMedals();
      }
   }
}

