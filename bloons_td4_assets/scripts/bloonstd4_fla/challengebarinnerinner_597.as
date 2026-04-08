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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2199")]
   public dynamic class challengebarinnerinner_597 extends MovieClip
   {
      
      public var msg_txt:TextField;
      
      public var okbtn:SimpleButton;
      
      public var medal:MovieClip;
      
      public function challengebarinnerinner_597()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function clickBtn(param1:MouseEvent) : *
      {
         parent.parent.gotoAndPlay("drawOff");
      }
      
      internal function frame1() : *
      {
         this.okbtn.addEventListener(MouseEvent.CLICK,this.clickBtn);
      }
   }
}

