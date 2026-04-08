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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2364")]
   public dynamic class newtrackavail_alert_652 extends MovieClip
   {
      
      public var btd5i_btn:SimpleButton;
      
      public function newtrackavail_alert_652()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function clickedBtd5(param1:Event) : *
      {
         var _loc2_:String = "http://newgam.es/btd5ibtd4web";
         var _loc3_:URLRequest = new URLRequest(_loc2_);
         navigateToURL(_loc3_,"_blank");
      }
      
      internal function frame1() : *
      {
         this.btd5i_btn.addEventListener(MouseEvent.CLICK,this.clickedBtd5);
      }
   }
}

