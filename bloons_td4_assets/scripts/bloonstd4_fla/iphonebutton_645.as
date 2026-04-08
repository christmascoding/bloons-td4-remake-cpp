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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2359")]
   public dynamic class iphonebutton_645 extends MovieClip
   {
      
      public var getoniphone:SimpleButton;
      
      public var getonandroid:SimpleButton;
      
      public var getonipad:SimpleButton;
      
      public function iphonebutton_645()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function clickedIphone(param1:Event) : *
      {
         var _loc2_:String = "http://newgam.es/BTD4i";
         var _loc3_:URLRequest = new URLRequest(_loc2_);
         navigateToURL(_loc3_,"_blank");
      }
      
      public function clickedIpad(param1:Event) : *
      {
         var _loc2_:String = "http://newgam.es/BTD4iHD";
         var _loc3_:URLRequest = new URLRequest(_loc2_);
         navigateToURL(_loc3_,"_blank");
      }
      
      public function clickedDroid(param1:Event) : *
      {
         var _loc2_:String = "http://newgam.es/btd4droid";
         var _loc3_:URLRequest = new URLRequest(_loc2_);
         navigateToURL(_loc3_,"_blank");
      }
      
      internal function frame1() : *
      {
         this.getoniphone.addEventListener(MouseEvent.CLICK,this.clickedIphone);
         this.getonipad.addEventListener(MouseEvent.CLICK,this.clickedIpad);
         this.getonandroid.addEventListener(MouseEvent.CLICK,this.clickedDroid);
      }
   }
}

