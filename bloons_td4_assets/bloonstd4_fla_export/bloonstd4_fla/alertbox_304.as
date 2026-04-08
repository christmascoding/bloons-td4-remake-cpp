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
   
   public dynamic class alertbox_304 extends MovieClip
   {
      
      public var msg_txt:TextField;
      
      public var closebtn:SimpleButton;
      
      public function alertbox_304()
      {
         super();
      }
      
      public function clickCloseBtn(param1:Event) : *
      {
         visible = false;
         parent.alertOpen = false;
      }
   }
}

