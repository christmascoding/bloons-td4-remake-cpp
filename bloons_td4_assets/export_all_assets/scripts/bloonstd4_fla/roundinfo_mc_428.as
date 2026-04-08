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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol1667")]
   public dynamic class roundinfo_mc_428 extends MovieClip
   {
      
      public var getmorelives:MovieClip;
      
      public var getmorecash:MovieClip;
      
      public var money_txt:TextField;
      
      public var lives_txt:TextField;
      
      public function roundinfo_mc_428()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function doFirstClick(param1:Event) : *
      {
         param1.currentTarget.removeEventListener(MouseEvent.CLICK,this.doFirstClick);
         param1.currentTarget.addEventListener(MouseEvent.CLICK,this.doClickMore);
         param1.currentTarget.gotoAndPlay("drawOn");
      }
      
      public function doRollOut(param1:Event) : *
      {
         param1.currentTarget.removeEventListener(MouseEvent.CLICK,this.doClickMore);
         param1.currentTarget.addEventListener(MouseEvent.CLICK,this.doFirstClick);
         if(param1.currentTarget.currentFrame > 1)
         {
            param1.currentTarget.gotoAndPlay("drawOff");
         }
      }
      
      public function doClickMore(param1:Event) : *
      {
         if(param1.currentTarget.name == "getmorecash")
         {
            parent.showItemStore("morecash");
         }
         if(param1.currentTarget.name == "getmorelives")
         {
            parent.showItemStore("morelives");
         }
         this.doRollOut(param1);
      }
      
      internal function frame1() : *
      {
         this.getmorecash.addEventListener(MouseEvent.CLICK,this.doFirstClick);
         this.getmorelives.addEventListener(MouseEvent.CLICK,this.doFirstClick);
         this.getmorecash.addEventListener(MouseEvent.ROLL_OUT,this.doRollOut);
         this.getmorelives.addEventListener(MouseEvent.ROLL_OUT,this.doRollOut);
      }
   }
}

