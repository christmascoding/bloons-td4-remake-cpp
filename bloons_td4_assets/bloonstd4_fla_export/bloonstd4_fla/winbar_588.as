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
   
   public dynamic class winbar_588 extends MovieClip
   {
      
      public var msg_txt:TextField;
      
      public var keepgoingbtn:SimpleButton;
      
      public var okbtn:SimpleButton;
      
      public var medal:MovieClip;
      
      public var submitbtn:SimpleButton;
      
      public function winbar_588()
      {
         super();
      }
      
      public function clickBtn(param1:MouseEvent) : *
      {
         parent.parent.gotoAndPlay("drawOff");
      }
      
      public function clickSubmitBtn(param1:MouseEvent) : *
      {
         parent.parent.parent.submitRank();
      }
      
      public function keepgoing(param1:MouseEvent) : *
      {
         parent.parent.visible = false;
         parent.parent.parent.freePlayMode();
      }
   }
}

