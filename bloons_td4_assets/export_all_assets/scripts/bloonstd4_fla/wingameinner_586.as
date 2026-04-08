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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2195")]
   public dynamic class wingameinner_586 extends MovieClip
   {
      
      public var inner:MovieClip;
      
      public var nohitbtn:SimpleButton;
      
      public function wingameinner_586()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function nohitplz(param1:MouseEvent) : *
      {
      }
      
      internal function frame1() : *
      {
         stop();
         this.nohitbtn.addEventListener(MouseEvent.CLICK,this.nohitplz);
      }
   }
}

